const vscode = require("vscode");
const cp = require("child_process");
const fs = require("fs");
const path = require("path");

let clientProc = null;
let nextId = 1;
let pending = new Map();
let recvBuf = Buffer.alloc(0);
let diagCollection = null;
let outputChannel = null;

function resolveLspPath() {
    const cfg = vscode.workspace.getConfiguration("she");
    const configured = (cfg.get("lsp.path") || "").trim();
    if (configured && fs.existsSync(configured)) {
        return configured;
    }
    const folders = vscode.workspace.workspaceFolders || [];
    for (const f of folders) {
        const cand = path.join(f.uri.fsPath, "build", "she-lsp");
        if (fs.existsSync(cand)) {
            return cand;
        }
    }
    return "she-lsp";
}

function resolveShecEnv() {
    const cfg = vscode.workspace.getConfiguration("she");
    const configured = (cfg.get("compiler.path") || "").trim();
    if (configured) return configured;
    const folders = vscode.workspace.workspaceFolders || [];
    for (const f of folders) {
        const cand = path.join(f.uri.fsPath, "build", "shec");
        if (fs.existsSync(cand)) return cand;
    }
    return "";
}

function sendMsg(obj) {
    if (!clientProc || !clientProc.stdin.writable) return;
    const body = Buffer.from(JSON.stringify(obj), "utf8");
    const header = Buffer.from(`Content-Length: ${body.length}\r\n\r\n`, "ascii");
    clientProc.stdin.write(Buffer.concat([header, body]));
}

function sendRequest(method, params) {
    const id = nextId++;
    return new Promise((resolve) => {
        pending.set(id, resolve);
        sendMsg({ jsonrpc: "2.0", id, method, params });
        setTimeout(() => {
            if (pending.has(id)) {
                pending.delete(id);
                resolve(null);
            }
        }, 4000);
    });
}

function sendNotification(method, params) {
    sendMsg({ jsonrpc: "2.0", method, params });
}

function handleMessage(msg) {
    if (msg.error && outputChannel) {
        outputChannel.appendLine(`LSP error response (${msg.error.code}): ${msg.error.message}`);
    }
    if (msg.id !== undefined && pending.has(msg.id)) {
        const resolve = pending.get(msg.id);
        pending.delete(msg.id);
        resolve(msg.error ? null : msg.result);
        return;
    }
    if (msg.method === "textDocument/publishDiagnostics" && msg.params && diagCollection) {
        const uri = vscode.Uri.parse(msg.params.uri);
        const diags = (msg.params.diagnostics || []).map((d) => {
            const r = new vscode.Range(
                d.range.start.line,
                d.range.start.character,
                d.range.end.line,
                d.range.end.character
            );
            let sev = vscode.DiagnosticSeverity.Error;
            if (d.severity === 2) sev = vscode.DiagnosticSeverity.Warning;
            else if (d.severity === 3) sev = vscode.DiagnosticSeverity.Information;
            else if (d.severity === 4) sev = vscode.DiagnosticSeverity.Hint;
            const diag = new vscode.Diagnostic(r, d.message, sev);
            diag.source = d.source || "shec";
            if (Array.isArray(d.tags)) {
                diag.tags = d.tags.map((t) => t === 1 ? vscode.DiagnosticTag.Unnecessary : vscode.DiagnosticTag.Deprecated);
            }
            return diag;
        });
        diagCollection.set(uri, diags);
    }
}

function onData(chunk) {
    recvBuf = Buffer.concat([recvBuf, chunk]);
    while (true) {
        const sep = recvBuf.indexOf("\r\n\r\n");
        if (sep === -1) break;
        const headerStr = recvBuf.slice(0, sep).toString("ascii");
        const m = /Content-Length:\s*(\d+)/i.exec(headerStr);
        if (!m) {
            recvBuf = recvBuf.slice(sep + 4);
            continue;
        }
        const len = parseInt(m[1], 10);
        const total = sep + 4 + len;
        if (recvBuf.length < total) break;
        const bodyStr = recvBuf.slice(sep + 4, total).toString("utf8");
        recvBuf = recvBuf.slice(total);
        try {
            handleMessage(JSON.parse(bodyStr));
        } catch (err) {
            if (outputChannel) outputChannel.appendLine(`JSON parse error: ${err.message}`);
        }
    }
}

async function startClient(context) {
    stopClient();
    const lspBin = resolveLspPath();
    const shecPath = resolveShecEnv();
    const env = { ...process.env };
    if (shecPath) env.SHEC_PATH = shecPath;

    const rootUri = vscode.workspace.workspaceFolders && vscode.workspace.workspaceFolders.length > 0
        ? vscode.workspace.workspaceFolders[0].uri.toString()
        : null;
    const cwd = vscode.workspace.workspaceFolders && vscode.workspace.workspaceFolders.length > 0
        ? vscode.workspace.workspaceFolders[0].uri.fsPath
        : (path.isAbsolute(lspBin) ? path.dirname(path.dirname(lspBin)) : undefined);

    outputChannel.appendLine(`Starting she-lsp: ${lspBin} (cwd: ${cwd || "default"})`);
    const proc = cp.spawn(lspBin, [], { cwd, stdio: ["pipe", "pipe", "pipe"], env });
    clientProc = proc;
    proc.stdout.on("data", onData);
    proc.stderr.on("data", (d) => outputChannel.appendLine(d.toString("utf8").trim()));
    proc.on("error", (err) => outputChannel.appendLine(`LSP error: ${err.message}`));
    proc.on("exit", (code, signal) => {
        outputChannel.appendLine(`she-lsp exited (code=${code}, signal=${signal})`);
        if (clientProc === proc) {
            clientProc = null;
            for (const [, resolve] of pending) {
                resolve(null);
            }
            pending.clear();
            recvBuf = Buffer.alloc(0);
        }
    });

    await sendRequest("initialize", {
        processId: process.pid,
        rootUri,
        capabilities: {},
    });
    sendNotification("initialized", {});

    for (const doc of vscode.workspace.textDocuments) {
        if (doc.languageId === "she") {
            sendNotification("textDocument/didOpen", {
                textDocument: {
                    uri: doc.uri.toString(),
                    languageId: "she",
                    version: doc.version,
                    text: doc.getText(),
                },
            });
        }
    }
}

async function stopClient() {
    if (clientProc) {
        try {
            await Promise.race([
                sendRequest("shutdown", {}),
                new Promise((resolve) => setTimeout(resolve, 1000)),
            ]);
            sendNotification("exit", {});
            clientProc.kill();
        } catch (_) {}
        clientProc = null;
    }
    pending.clear();
    recvBuf = Buffer.alloc(0);
}

function activate(context) {
    outputChannel = vscode.window.createOutputChannel("She Language Server");
    diagCollection = vscode.languages.createDiagnosticCollection("she");
    context.subscriptions.push(outputChannel, diagCollection);

    startClient(context);

    context.subscriptions.push(
        vscode.commands.registerCommand("she.restartLsp", () => startClient(context)),
        vscode.workspace.onDidOpenTextDocument((doc) => {
            if (doc.languageId === "she") {
                sendNotification("textDocument/didOpen", {
                    textDocument: {
                        uri: doc.uri.toString(),
                        languageId: "she",
                        version: doc.version,
                        text: doc.getText(),
                    },
                });
            }
        }),
        vscode.workspace.onDidChangeTextDocument((e) => {
            if (e.document.languageId === "she") {
                sendNotification("textDocument/didChange", {
                    textDocument: { uri: e.document.uri.toString(), version: e.document.version },
                    contentChanges: [{ text: e.document.getText() }],
                });
            }
        }),
        vscode.workspace.onDidSaveTextDocument((doc) => {
            if (doc.languageId === "she") {
                sendNotification("textDocument/didSave", {
                    textDocument: { uri: doc.uri.toString() },
                });
            }
        }),
        vscode.workspace.onDidCloseTextDocument((doc) => {
            if (doc.languageId === "she") {
                diagCollection.delete(doc.uri);
                sendNotification("textDocument/didClose", {
                    textDocument: { uri: doc.uri.toString() },
                });
            }
        }),
        vscode.languages.registerHoverProvider("she", {
            async provideHover(doc, pos) {
                const res = await sendRequest("textDocument/hover", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                });
                if (!res || !res.contents) return null;
                return new vscode.Hover(new vscode.MarkdownString(res.contents.value));
            },
        }),
        vscode.languages.registerDefinitionProvider("she", {
            async provideDefinition(doc, pos) {
                const res = await sendRequest("textDocument/definition", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                });
                if (!res || !res.uri) return null;
                const r = new vscode.Range(
                    res.range.start.line,
                    res.range.start.character,
                    res.range.end.line,
                    res.range.end.character
                );
                return new vscode.Location(vscode.Uri.parse(res.uri), r);
            },
        }),
        vscode.languages.registerDocumentSymbolProvider("she", {
            async provideDocumentSymbols(doc) {
                const res = await sendRequest("textDocument/documentSymbol", {
                    textDocument: { uri: doc.uri.toString() },
                });
                if (!Array.isArray(res)) return [];
                return res.map((s) => {
                    const r = new vscode.Range(
                        s.range.start.line,
                        s.range.start.character,
                        s.range.end.line,
                        s.range.end.character
                    );
                    const sr = s.selectionRange
                        ? new vscode.Range(
                              s.selectionRange.start.line,
                              s.selectionRange.start.character,
                              s.selectionRange.end.line,
                              s.selectionRange.end.character
                          )
                        : r;
                    return new vscode.DocumentSymbol(s.name, s.detail || "", s.kind, r, sr);
                });
            },
        }),
        vscode.languages.registerCompletionItemProvider(
            "she",
            {
                async provideCompletionItems(doc, pos) {
                    const res = await sendRequest("textDocument/completion", {
                        textDocument: { uri: doc.uri.toString() },
                        position: { line: pos.line, character: pos.character },
                    });
                    if (!Array.isArray(res)) return [];
                    return res.map((it) => {
                        const ci = new vscode.CompletionItem(it.label, it.kind);
                        if (it.detail) ci.detail = it.detail;
                        if (it.documentation && it.documentation.value) {
                            ci.documentation = new vscode.MarkdownString(it.documentation.value);
                        }
                        return ci;
                    });
                },
            },
            ".",
            ":",
            "#"
        ),
        vscode.languages.registerDocumentFormattingEditProvider("she", {
            async provideDocumentFormattingEdits(doc, options) {
                const res = await sendRequest("textDocument/formatting", {
                    textDocument: { uri: doc.uri.toString() },
                    options: {
                        tabSize: options.tabSize,
                        insertSpaces: options.insertSpaces,
                    },
                });
                if (!Array.isArray(res)) return [];
                return res.map((ed) => {
                    const r = new vscode.Range(
                        ed.range.start.line,
                        ed.range.start.character,
                        ed.range.end.line,
                        ed.range.end.character
                    );
                    return vscode.TextEdit.replace(r, ed.newText);
                });
            },
        }),
        vscode.languages.registerReferenceProvider("she", {
            async provideReferences(doc, pos) {
                const res = await sendRequest("textDocument/references", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                    context: { includeDeclaration: true },
                });
                if (!Array.isArray(res)) return [];
                return res.map((loc) => new vscode.Location(
                    vscode.Uri.parse(loc.uri),
                    new vscode.Range(loc.range.start.line, loc.range.start.character, loc.range.end.line, loc.range.end.character)
                ));
            },
        }),
        vscode.languages.registerDocumentHighlightProvider("she", {
            async provideDocumentHighlights(doc, pos) {
                const res = await sendRequest("textDocument/documentHighlight", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                });
                if (!Array.isArray(res)) return [];
                return res.map((h) => new vscode.DocumentHighlight(
                    new vscode.Range(h.range.start.line, h.range.start.character, h.range.end.line, h.range.end.character),
                    h.kind || vscode.DocumentHighlightKind.Text
                ));
            },
        }),
        vscode.languages.registerRenameProvider("she", {
            async prepareRename(doc, pos) {
                const res = await sendRequest("textDocument/prepareRename", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                });
                if (!res || !res.range) return null;
                return {
                    range: new vscode.Range(res.range.start.line, res.range.start.character, res.range.end.line, res.range.end.character),
                    placeholder: res.placeholder || "",
                };
            },
            async provideRenameEdits(doc, pos, newName) {
                const res = await sendRequest("textDocument/rename", {
                    textDocument: { uri: doc.uri.toString() },
                    position: { line: pos.line, character: pos.character },
                    newName,
                });
                if (!res || !res.changes) return null;
                const we = new vscode.WorkspaceEdit();
                for (const [u, edits] of Object.entries(res.changes)) {
                    const targetUri = vscode.Uri.parse(u);
                    for (const ed of edits) {
                        we.replace(
                            targetUri,
                            new vscode.Range(ed.range.start.line, ed.range.start.character, ed.range.end.line, ed.range.end.character),
                            ed.newText
                        );
                    }
                }
                return we;
            },
        }),
        vscode.languages.registerWorkspaceSymbolProvider("she", {
            async provideWorkspaceSymbols(query) {
                const res = await sendRequest("workspace/symbol", { query });
                if (!Array.isArray(res)) return [];
                return res.map((s) => new vscode.SymbolInformation(
                    s.name,
                    s.kind,
                    "",
                    new vscode.Location(
                        vscode.Uri.parse(s.location.uri),
                        new vscode.Range(s.location.range.start.line, s.location.range.start.character, s.location.range.end.line, s.location.range.end.character)
                    )
                ));
            },
        }),
        vscode.languages.registerFoldingRangeProvider("she", {
            async provideFoldingRanges(doc) {
                const res = await sendRequest("textDocument/foldingRange", {
                    textDocument: { uri: doc.uri.toString() },
                });
                if (!Array.isArray(res)) return [];
                return res.map((f) => {
                    let kind = undefined;
                    if (f.kind === "comment") kind = vscode.FoldingRangeKind.Comment;
                    else if (f.kind === "imports") kind = vscode.FoldingRangeKind.Imports;
                    else if (f.kind === "region") kind = vscode.FoldingRangeKind.Region;
                    return new vscode.FoldingRange(f.startLine, f.endLine, kind);
                });
            },
        }),
        vscode.languages.registerCodeActionsProvider("she", {
            async provideCodeActions(doc, range, context) {
                const res = await sendRequest("textDocument/codeAction", {
                    textDocument: { uri: doc.uri.toString() },
                    range: {
                        start: { line: range.start.line, character: range.start.character },
                        end: { line: range.end.line, character: range.end.character },
                    },
                    context: { diagnostics: context.diagnostics || [] },
                });
                if (!Array.isArray(res)) return [];
                return res.map((ca) => {
                    let kind = vscode.CodeActionKind.QuickFix;
                    if (ca.kind === "refactor") kind = vscode.CodeActionKind.Refactor;
                    else if (ca.kind === "source") kind = vscode.CodeActionKind.Source;
                    const act = new vscode.CodeAction(ca.title, kind);
                    if (ca.edit && ca.edit.changes) {
                        const we = new vscode.WorkspaceEdit();
                        for (const [u, edits] of Object.entries(ca.edit.changes)) {
                            const targetUri = vscode.Uri.parse(u);
                            for (const ed of edits) {
                                we.replace(
                                    targetUri,
                                    new vscode.Range(ed.range.start.line, ed.range.start.character, ed.range.end.line, ed.range.end.character),
                                    ed.newText
                                );
                            }
                        }
                        act.edit = we;
                    }
                    return act;
                });
            },
        }),
        vscode.languages.registerSignatureHelpProvider(
            "she",
            {
                async provideSignatureHelp(doc, pos) {
                    const res = await sendRequest("textDocument/signatureHelp", {
                        textDocument: { uri: doc.uri.toString() },
                        position: { line: pos.line, character: pos.character },
                    });
                    if (!res || !Array.isArray(res.signatures) || res.signatures.length === 0) return null;
                    const sh = new vscode.SignatureHelp();
                    sh.activeSignature = res.activeSignature || 0;
                    sh.activeParameter = res.activeParameter || 0;
                    sh.signatures = res.signatures.map((s) => {
                        const si = new vscode.SignatureInformation(s.label);
                        if (s.documentation && s.documentation.value) {
                            si.documentation = new vscode.MarkdownString(s.documentation.value);
                        }
                        if (Array.isArray(s.parameters)) {
                            si.parameters = s.parameters.map((p) => new vscode.ParameterInformation(p.label));
                        }
                        return si;
                    });
                    return sh;
                },
            },
            "(",
            ","
        )
    );
}

function deactivate() {
    return stopClient();
}

module.exports = { activate, deactivate };
