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
    if (msg.id !== undefined && pending.has(msg.id)) {
        const resolve = pending.get(msg.id);
        pending.delete(msg.id);
        resolve(msg.result);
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
            const diag = new vscode.Diagnostic(r, d.message, vscode.DiagnosticSeverity.Error);
            diag.source = d.source || "shec";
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
    clientProc = cp.spawn(lspBin, [], { cwd, stdio: ["pipe", "pipe", "pipe"], env });
    clientProc.stdout.on("data", onData);
    clientProc.stderr.on("data", (d) => outputChannel.appendLine(d.toString("utf8").trim()));
    clientProc.on("error", (err) => outputChannel.appendLine(`LSP error: ${err.message}`));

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

function stopClient() {
    if (clientProc) {
        try {
            sendRequest("shutdown", {});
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
                    const r = new vscode.Range(s.range.start.line, 0, s.range.end.line, s.range.end.character);
                    return new vscode.DocumentSymbol(s.name, s.detail || "", s.kind, r, r);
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
        })
    );
}

function deactivate() {
    stopClient();
}

module.exports = { activate, deactivate };
