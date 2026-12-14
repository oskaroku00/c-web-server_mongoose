#include "include/arch.h"
#include "include/mongoose.h"
#include "include/user.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define STB_DS_IMPLEMENTATION
#include "include/stb_ds.h"

typedef struct {
    char *items[128];
    size_t count;
    size_t capacity;
} string_view;

#define DEFAULT_ARRAY_CAPACITY 256
#define da_append(xs, x)                                                                                               \
    do {                                                                                                               \
        if (xs.count >= xs.capacity) {                                                                                 \
            if (xs.capacity == 0)                                                                                      \
                xs.capacity = 256;                                                                                     \
            else                                                                                                       \
                xs.capacity *= 2;                                                                                      \
            xs.items = realloc(xs.items, xs.capacity * sizeof(*xs.items));                                             \
        }                                                                                                              \
        xs.items[xs.count++] = i;                                                                                      \
    } while (0)

#define USER_COUNT 64
#define MAX_USER_LEN 32
user_t users[USER_COUNT];
uint32_t user_index = 0;
char *invalid_string = "";

#define RESPONSE_LENGTH 2048

#define SERVE_FILE_STATIC(path) ((const char *const)("./web_root/" path))
#include <stdio.h>

#define SERVE_FILE_FMT "./web_root/%s"

// char buf[256];
// snprintf(buf, sizeof(buf), SERVE_FILE_FMT, filename);

void user_id_handler(struct mg_connection *c, struct mg_http_message *hm, uint32_t id) {
    if (id >= user_index) {
        mg_http_reply(c, 404, "", "User not found.\n"); // not found
        return;
    }

    if (mg_strcmp(hm->method, mg_str("GET")) == 0) {
        char response[RESPONSE_LENGTH] = {0};
        const user_t *user = &users[id];
        snprintf(response, RESPONSE_LENGTH, "user { id: %d, name: %s, reg_date: %ld }\n", user->id, user->name,
                 (long)user->reg_date);

        mg_http_reply(c, 200, "", "%s", response);
    } else {
        mg_http_reply(c, 405, "", "Method not allowed.\n"); // method not allowed
    }
}

void user_handler(struct mg_connection *c, struct mg_http_message *hm) {
    if (mg_strcmp(hm->method, mg_str("POST")) == 0) {
        char *name = mg_json_get_str(hm->body, "$.name");
        if (name == NULL) {
            mg_http_reply(c, 400, "", "Name is null.\n"); // bad request
            return;
        }

        if (user_index >= USER_COUNT) {
            mg_http_reply(c, 403, "", "Maximum user count reached.\n"); // forbidden
            return;
        }
        size_t name_tam = strlen(name);
        // user input validation of string
        // if (strcspn(name, invalid_string) < name_tam) {
        //     MG_INFO(("Rejected name\n"));
        //     MG_INFO(("%s\n", name));
        //     mg_http_reply(c, 403, "", "Forbidden name formatting"); // forbidden
        //     return;
        // }
        if (strlen(name) >= MAX_USER_LEN) {
            mg_http_reply(c, 403, "", "Name size exceeded\nMax is %d characters", MAX_USER_LEN); // forbidden
        }

        time_t reg_date = time(NULL);

        users[user_index].id = user_index;
        users[user_index].name = name;
        users[user_index].reg_date = reg_date;
        user_index++;

        mg_http_reply(c, 200, "", "User creaited.\n");

    } else if (mg_strcmp(hm->method, mg_str("GET")) == 0) {
        char *response = NULL;
        char *json_formatting = "user { id: %d, name: %s, reg_date: %ld }\n";
        arrsetlen(response, user_index * (MAX_USER_LEN + strlen(json_formatting) * 2));
        MG_INFO(("%d", arrlenu(response)));
        // char response[RESPONSE_LENGTH] = {0};

        int offset = 0;
        for (size_t i = 0; i < user_index && offset < user_index * MAX_USER_LEN; i++) {
            offset += snprintf(response + offset, (user_index * MAX_USER_LEN) - offset,
                               "user { id: %d, name: %s, reg_date: %ld }\n", users[i].id, users[i].name,
                               (long)users[i].reg_date);
        }

        mg_http_reply(c, 200, "", "%s", response);

        stbds_arrfreef(response);
    } else {
        mg_http_reply(c, 405, "", "Method not allowed.\n"); // method not allowed
    }
}

void ev_handler(struct mg_connection *c, int ev, void *ev_data) {
    if (ev == MG_EV_HTTP_MSG) {
        MG_INFO(("Connection established \n\n"));
        struct mg_http_message *hm = (struct mg_http_message *)ev_data;

        struct mg_http_serve_opts opts =
            (struct mg_http_serve_opts){.root_dir = "./web_root/", .page404 = SERVE_FILE_STATIC("404.html")};

        struct mg_str params[1];

        if (mg_match(hm->uri, mg_str("/api/user"), NULL)) {
            user_handler(c, hm);
        } else if (mg_match(hm->uri, mg_str("/api/user/*"), params)) {
            uint32_t id;
            mg_str_to_num(params[0], 10, (void *)&id, sizeof(id));
            user_id_handler(c, hm, id);
        } else if (mg_match(hm->uri, mg_str("/api/server"), NULL)) {
            MG_INFO(("Server Route \n\n"));
            char server[64];
            snprintf(server, 64, "%s %s %s %s", get_os(), get_architecture(), get_libc(), get_compiler());
            mg_http_reply(c, 200, "", server);
        } else if (mg_match(hm->uri, mg_str("/TODO"), NULL)) {
            MG_INFO(("Serving URI: \n\n%s\n\n", (*hm).uri));
            MG_INFO(("Serving FILE: \n\n%s\n\n", SERVE_FILE_STATIC("TODO.html")));
            mg_http_serve_file(c, hm, SERVE_FILE_STATIC("TODO.html"), &opts);

        } else {
            MG_INFO(("Serving URI \n\n%s\n\n", (*hm).uri));
            MG_INFO(("404 \n\n%s\n\n", (opts).page404));
            MG_INFO(("DIR: \n\n%s\n\n", (opts).root_dir));
            mg_http_serve_dir(c, hm, &opts);
        }
    }
}

int main(void) {
    MG_INFO(("starting...\n"));
    MG_INFO(("os: %s\n", get_os()));
    MG_INFO(("arch: %s\n", get_architecture()));
    MG_INFO(("libc: %s\n", get_libc()));
    MG_INFO(("compiler: %s\n", get_compiler()));
    mg_log_set(MG_LL_DEBUG); // Set log level to info

    fflush(stdout);

    struct mg_mgr mgr; // Declare event manager
    mg_mgr_init(&mgr); // Initialise event manager

    char bind_addr_http[256];

    const char *addr_http = "http://127.0.0.1";
    snprintf(bind_addr_http, 256, "%s:%s", addr_http, "8080");

    struct mg_connection *conn_https = mg_http_listen(&mgr, bind_addr_http, ev_handler, NULL); // Setup listener https

    if (conn_https == NULL) {
        perror("mg_http_listen");
        return 1;
    }

    MG_INFO(("started mongoose server at %s\n", bind_addr_http));
    fflush(stdout);

    for (;;) { // Run an infinite event loop
        mg_mgr_poll(&mgr, 1000);
    }

    return 0;
}
