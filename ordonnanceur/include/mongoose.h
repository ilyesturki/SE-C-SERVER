#ifndef MONGOOSE_H
#define MONGOOSE_H

#include <stddef.h>
#include <stdarg.h>

struct mg_mgr {
    int dummy;
};

struct mg_connection {
    void (*fn)(struct mg_connection *, int, void *);
};

struct mg_str {
    const char *ptr;
    size_t len;
};

struct mg_http_message {
    struct mg_str method, uri, query;
};

typedef void (*mg_event_handler_t)(struct mg_connection *, int, void *);

#define MG_EV_HTTP_MSG 1000

void mg_mgr_init(struct mg_mgr *);
void mg_mgr_free(struct mg_mgr *);
void mg_mgr_poll(struct mg_mgr *, int);

struct mg_connection *mg_http_listen(struct mg_mgr *, const char *,
                                     mg_event_handler_t, void *);

int mg_http_get_var(const struct mg_str *, const char *name,
                    char *buf, size_t len);

int mg_http_match_uri(const struct mg_http_message *, const char *);

void mg_http_reply(struct mg_connection *, int status_code,
                   const char *headers, const char *body_fmt, ...);

#endif
