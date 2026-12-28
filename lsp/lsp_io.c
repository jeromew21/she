#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

static int she_lsp_strncasecmp(const char *a, const char *b, size_t n) {
    for (size_t i = 0; i < n; i++) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];
        if (ca >= 'A' && ca <= 'Z') ca = (unsigned char)(ca + ('a' - 'A'));
        if (cb >= 'A' && cb <= 'Z') cb = (unsigned char)(cb + ('a' - 'A'));
        if (ca != cb) return (int)ca - (int)cb;
        if (ca == '\0') return 0;
    }
    return 0;
}

static char *g_lsp_buf = NULL;
static size_t g_lsp_cap = 0;
static int g_lsp_stdio_init = 0;

static void she_lsp_ensure_binary_stdio(void) {
    if (!g_lsp_stdio_init) {
        g_lsp_stdio_init = 1;
#ifdef _WIN32
        _setmode(_fileno(stdin), _O_BINARY);
        _setmode(_fileno(stdout), _O_BINARY);
#endif
    }
}

const char *she_lsp_read_msg(void) {
    she_lsp_ensure_binary_stdio();
    char line[1024];
    long content_len = -1;
    int saw_header = 0;
    int bad_len = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        int had_nl = (len > 0 && line[len - 1] == '\n');
        if (!had_nl && len < sizeof(line) - 1) {
            bad_len = 1;
        }
        if (!had_nl) {
            int ch;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {}
        }
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            if (!saw_header) {
                continue;
            }
            break;
        }
        saw_header = 1;
        if (she_lsp_strncasecmp(line, "Content-Length:", 15) == 0) {
            if (content_len >= 0) {
                bad_len = 1;
                continue;
            }
            const char *p = line + 15;
            while (*p == ' ' || *p == '\t') p++;
            if (*p == '\0') {
                bad_len = 1;
                continue;
            }
            errno = 0;
            char *endp = NULL;
            long v = strtol(p, &endp, 10);
            while (endp && (*endp == ' ' || *endp == '\t')) endp++;
            if (errno != 0 || !endp || *endp != '\0' || v <= 0 || v > 67108864L) {
                bad_len = 1;
            } else {
                content_len = v;
            }
        }
    }

    if (!saw_header) {
        return "";
    }
    if (bad_len || content_len <= 0 || content_len > 67108864L) {
        return "__LSP_FRAME_ERR__";
    }

    if ((size_t)content_len + 1 > g_lsp_cap) {
        size_t new_cap = (size_t)content_len + 1;
        char *nb = (char *)realloc(g_lsp_buf, new_cap);
        if (!nb) {
            return "";
        }
        g_lsp_buf = nb;
        g_lsp_cap = new_cap;
    }

    size_t got = 0;
    while (got < (size_t)content_len) {
        size_t n = fread(g_lsp_buf + got, 1, (size_t)content_len - got, stdin);
        if (n == 0) {
            return "";
        }
        got += n;
    }
    g_lsp_buf[got] = '\0';
    return g_lsp_buf;
}

void she_lsp_write_msg(const char *json) {
    she_lsp_ensure_binary_stdio();
    if (!json) json = "{}";
    size_t len = strlen(json);
    if (fprintf(stdout, "Content-Length: %zu\r\n\r\n%s", len, json) < 0 ||
        fflush(stdout) != 0 || ferror(stdout)) {
        exit(0);
    }
}

void she_lsp_log(const char *msg) {
    if (msg) {
        fprintf(stderr, "[she-lsp] %s\n", msg);
        fflush(stderr);
    }
}
