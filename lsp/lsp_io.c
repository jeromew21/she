#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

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

    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) {
            break;
        }
        if (strncmp(line, "Content-Length:", 15) == 0) {
            content_len = strtol(line + 15, NULL, 10);
        }
    }

    if (content_len <= 0 || content_len > 67108864L) {
        return "";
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
    fprintf(stdout, "Content-Length: %zu\r\n\r\n%s", len, json);
    fflush(stdout);
}

void she_lsp_log(const char *msg) {
    if (msg) {
        fprintf(stderr, "[she-lsp] %s\n", msg);
        fflush(stderr);
    }
}
