#include "../lib/mongoose.h"
#include "../lib/cJSON.h"
#include "orm.h"
#include "graph_logic.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void send_cors_headers(struct mg_connection *c) {
    mg_http_reply(c, 200, "Access-Control-Allow-Origin: *\r\nAccess-Control-Allow-Headers: *\r\n", "");
}

static void ev_handler(struct mg_connection *c, int ev, void *ev_data) {
    if (ev == MG_EV_HTTP_MSG) {
        struct mg_http_message *hm = (struct mg_http_message *) ev_data;

        // Handle CORS Preflight
        if (hm->method.len == 7 && strncmp(hm->method.buf, "OPTIONS", 7) == 0) {
            send_cors_headers(c);
            return;
        }

        if (hm->uri.len == 14 && strncmp(hm->uri.buf, "/api/buildings", 14) == 0) {
            Building *b;
            int count = Building_findAll(&b);
            cJSON *arr = cJSON_CreateArray();
            for (int i=0; i<count; i++) {
                cJSON *obj = cJSON_CreateObject();
                cJSON_AddNumberToObject(obj, "id", b[i].id);
                cJSON_AddStringToObject(obj, "name", b[i].name);
                cJSON_AddStringToObject(obj, "description", b[i].description);
                cJSON_AddNumberToObject(obj, "x", b[i].x);
                cJSON_AddNumberToObject(obj, "y", b[i].y);
                cJSON_AddItemToArray(arr, obj);
            }
            if(count > 0) free(b);
            char *json_str = cJSON_PrintUnformatted(arr);
            mg_http_reply(c, 200, "Content-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\n", "%s\n", json_str);
            free(json_str);
            cJSON_Delete(arr);

        } else if (hm->uri.len == 10 && strncmp(hm->uri.buf, "/api/paths", 10) == 0) {
            PathEdge *p_edges;
            int count = PathEdge_findAll(&p_edges);
            cJSON *arr = cJSON_CreateArray();
            for (int i=0; i<count; i++) {
                cJSON *obj = cJSON_CreateObject();
                cJSON_AddNumberToObject(obj, "id", p_edges[i].id);
                cJSON_AddNumberToObject(obj, "sourceId", p_edges[i].source_id);
                cJSON_AddNumberToObject(obj, "targetId", p_edges[i].target_id);
                cJSON_AddNumberToObject(obj, "weight", p_edges[i].weight);
                cJSON_AddItemToArray(arr, obj);
            }
            if(count > 0) free(p_edges);
            char *json_str = cJSON_PrintUnformatted(arr);
            mg_http_reply(c, 200, "Content-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\n", "%s\n", json_str);
            free(json_str);
            cJSON_Delete(arr);

        } else if (hm->uri.len == 14 && strncmp(hm->uri.buf, "/api/calculate", 14) == 0) {
            char body[2048];
            snprintf(body, sizeof(body), "%.*s", (int)hm->body.len, hm->body.buf);
            cJSON *json = cJSON_Parse(body);
            if (!json) {
                mg_http_reply(c, 400, "Access-Control-Allow-Origin: *\r\n", "Invalid JSON\n");
                return;
            }

            cJSON *type = cJSON_GetObjectItem(json, "type");
            if (!cJSON_IsString(type)) {
                cJSON_Delete(json);
                mg_http_reply(c, 400, "Access-Control-Allow-Origin: *\r\n", "Missing type\n");
                return;
            }

            Building *b_ptr; int b_c = Building_findAll(&b_ptr);
            PathEdge *p_ptr; int p_c = PathEdge_findAll(&p_ptr);
            
            char *res_str = NULL;
            if (strcmp(type->valuestring, "shortest_path") == 0 || strcmp(type->valuestring, "all_paths") == 0) {
                cJSON *src = cJSON_GetObjectItem(json, "src");
                cJSON *dest = cJSON_GetObjectItem(json, "dest");
                if (cJSON_IsNumber(src) && cJSON_IsNumber(dest)) {
                    if (strcmp(type->valuestring, "shortest_path") == 0) {
                        res_str = calc_shortest_path(src->valueint, dest->valueint, b_ptr, b_c, p_ptr, p_c);
                    } else {
                        res_str = calc_all_paths(src->valueint, dest->valueint, b_ptr, b_c, p_ptr, p_c);
                    }
                }
            } else if (strcmp(type->valuestring, "mst") == 0) {
                res_str = calc_mst(b_ptr, b_c, p_ptr, p_c);
            }

            if (b_c > 0) free(b_ptr);
            if (p_c > 0) free(p_ptr);
            cJSON_Delete(json);

            if (res_str) {
                mg_http_reply(c, 200, "Content-Type: application/json\r\nAccess-Control-Allow-Origin: *\r\n", "%s\n", res_str);
                free(res_str);
            } else {
                mg_http_reply(c, 400, "Access-Control-Allow-Origin: *\r\n", "{\"error\": \"Invalid request parameters\"}\n");
            }

        } else {
            mg_http_reply(c, 404, "Access-Control-Allow-Origin: *\r\n", "Not Found\n");
        }
    }
}

int main(void) {
    struct mg_mgr mgr;
    mg_mgr_init(&mgr);
    mg_http_listen(&mgr, "http://0.0.0.0:8220", ev_handler, NULL);
    
    printf("Starting Pure C (No DB) Mongoose server on port 8220...\n");
    for (;;) {
        mg_mgr_poll(&mgr, 1000);
    }
    
    mg_mgr_free(&mgr);
    return 0;
}
