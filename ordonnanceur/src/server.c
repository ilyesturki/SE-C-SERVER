#include "mongoose.h"
#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT "8000"

static void handle_run(struct mg_connection *c, struct mg_http_message *hm) {
    char algo[32];
    struct Process processes[100];
    int process_count = 0;

    // ----- Parse JSON -----
    struct mg_str body = hm->body;
    char json[4096];
    snprintf(json, sizeof(json), "%.*s", (int)body.len, body.ptr);

    // Extract algorithm
    mg_json_get_str(json, "$.algo", algo, sizeof(algo));

    // Extract processes array
    process_count = mg_json_get_arr_len(json, "$.processes");
    for (int i = 0; i < process_count; i++) {
        char path[128];

        snprintf(path, sizeof(path), "$.processes[%d].id", i);
        processes[i].id = mg_json_get_long(json, path, 0);

        snprintf(path, sizeof(path), "$.processes[%d].arrival", i);
        processes[i].arrival_time = mg_json_get_long(json, path, 0);

        snprintf(path, sizeof(path), "$.processes[%d].burst", i);
        processes[i].burst_time = mg_json_get_long(json, path, 0);

        snprintf(path, sizeof(path), "$.processes[%d].priority", i);
        processes[i].priority = mg_json_get_long(json, path, 0);

        snprintf(path, sizeof(path), "$.processes[%d].queue", i);
        processes[i].queue_level = mg_json_get_long(json, path, 0);
    }

    // ----- Run scheduler -----
    struct ProcessResult results[200];
    int result_count = run_scheduler(processes, process_count, algo, results);

    // ----- Build JSON response -----
    mg_printf(c,
        "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n\r\n");

    mg_printf(c, "{ \"status\":\"ok\", \"algorithm\":\"%s\", \"result\":[", algo);

    for (int i = 0; i < result_count; i++) {
        mg_printf(c,
          "{\"id\":%d,\"start\":%d,\"finish\":%d}%s",
          results[i].process.id,
          results[i].start_time,
          results[i].finish_time,
          (i + 1 < result_count ? "," : "")
        );
    }

    mg_printf(c, "] }");
}

static void fn(struct mg_connection *c, int ev, void *ev_data, void *fn_data) {
    if (ev == MG_EV_HTTP_MSG) {
        struct mg_http_message *hm = (struct mg_http_message *) ev_data;

        if (mg_http_match_uri(hm, "/run")) {
            handle_run(c, hm);
        } else {
            mg_http_reply(c, 404, "", "Not found");
        }
    }
}

int run_server() {
    struct mg_mgr mgr;
    mg_mgr_init(&mgr);

    printf("API Server running on http://localhost:%s\n", PORT);
    mg_http_listen(&mgr, "http://0.0.0.0:" PORT, fn, NULL);

    for (;;) mg_mgr_poll(&mgr, 1000);

    mg_mgr_free(&mgr);
    return 0;
}
