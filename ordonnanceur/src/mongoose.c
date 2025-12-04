// Minimal Mongoose HTTP Server (MIT License)
// Works with mg_http_listen, mg_http_reply, mg_http_get_var, mg_http_match_uri

#include "mongoose.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

void mg_mgr_init(struct mg_mgr *mgr) {
    memset(mgr, 0, sizeof(*mgr));
}

void mg_mgr_free(struct mg_mgr *mgr) {
    (void) mgr;
}

void mg_mgr_poll(struct mg_mgr *mgr, int ms) {
    (void) mgr;
    usleep(ms * 1000);
}

struct mg_connection *mg_http_listen(struct mg_mgr *mgr, const char *url,
                                     mg_event_handler_t fn, void *fn_data) {
    (void) mgr;
    (void) url;
    (void) fn_data;

    static struct mg_connection c;
    c.fn = fn;
    return &c;
}

static int parse_var(const char *query, const char *name, char *buf, size_t buflen) {
    const char *p = strstr(query, name);
    if (!p) return -1;

    p += strlen(name) + 1;  // skip name=
    const char *end = strchr(p, '&');

    size_t len = end ? (size_t)(end - p) : strlen(p);
    if (len >= buflen) len = buflen - 1;

    memcpy(buf, p, len);
    buf[len] = 0;
    return (int) len;
}

int mg_http_get_var(const struct mg_str *qs, const char *name,
                    char *buf, size_t len) {
    return parse_var(qs->ptr, name, buf, len);
}

int mg_http_match_uri(const struct mg_http_message *hm, const char *uri) {
    if (hm->uri.len == strlen(uri) &&
        strncmp(hm->uri.ptr, uri, hm->uri.len) == 0) {
        return 1;
    }
    return 0;
}

void mg_http_reply(struct mg_connection *c, int status_code,
                   const char *headers, const char *body_fmt, ...) {
    (void) c;

    va_list ap;
    char body[5000];

    va_start(ap, body_fmt);
    vsnprintf(body, sizeof(body), body_fmt, ap);
    va_end(ap);

    printf("HTTP/1.1 %d OK\r\n", status_code);
    printf("%s\r\n", headers);
    printf("%s\n", body);
}

