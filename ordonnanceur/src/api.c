#include "mongoose.h"
#include "process.h"
#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PROCESS_FILE "config/processes.txt"
#define MAX_OUTPUT 65536

// Helper function to run scheduler and capture output as string
void capture_scheduler_output(int policy, Process plist[], int n, int quantum, char *buffer) {
    FILE *old_stdout = stdout;
    FILE *memstream = fmemopen(buffer, MAX_OUTPUT, "w");
    if (!memstream) return;

    stdout = memstream;
    run_scheduler(policy, plist, n, quantum);
    fflush(memstream);
    fclose(memstream);
    stdout = old_stdout;
}

// Map algo name to policy number
int algo_to_policy(const char *algo) {
    if (strcmp(algo, "fifo") == 0) return 1;
    if (strcmp(algo, "rr") == 0) return 2;
    if (strcmp(algo, "preemptive") == 0) return 3;
    if (strcmp(algo, "multilevel") == 0) return 4;
    if (strcmp(algo, "sjf") == 0) return 5;
    if (strcmp(algo, "nonpreemptive") == 0) return 6;
    if (strcmp(algo, "srtf") == 0) return 7;
    return -1;
}

// HTTP handler
static void handle_run(struct mg_connection *c, struct mg_http_message *hm) {
    char algo[32];
    int quantum = 0;
    mg_http_get_var(&hm->query, "algo", algo, sizeof(algo));
    mg_http_get_var(&hm->query, "quantum", (char *)&quantum, sizeof(int));

    int policy = algo_to_policy(algo);
    if (policy == -1) {
        mg_http_reply(c, 400, "Content-Type: application/json\r\n",
                      "{ \"error\": \"Invalid algorithm\" }");
        return;
    }

    Process plist[50];
    int count = 0;
    if (!lire_fichier_processus(PROCESS_FILE, plist, &count)) {
        mg_http_reply(c, 500, "Content-Type: application/json\r\n",
                      "{ \"error\": \"Failed to read process file\" }");
        return;
    }

    char output[MAX_OUTPUT] = {0};
    capture_scheduler_output(policy, plist, count, quantum, output);

    char json[MAX_OUTPUT + 128];
    snprintf(json, sizeof(json),
             "{ \"algorithm\": \"%s\", \"output\": \"%s\" }",
             algo, output);

    mg_http_reply(c, 200,
                  "Content-Type: application/json\r\n",
                  "%s", json);
}

int main(void) {
    struct mg_mgr mgr;
    mg_mgr_init(&mgr);
    mg_http_listen(&mgr, "http://localhost:8000", handle_run, &mgr);
    printf("API server running on http://localhost:8000\n");

    while (1) mg_mgr_poll(&mgr, 1000);
    mg_mgr_free(&mgr);
    return 0;
}
