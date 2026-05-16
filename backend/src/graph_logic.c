#include "graph_logic.h"
#include "../lib/cJSON.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_NODES 1000

typedef struct {
    int v;
    double weight;
    int edge_id;
    int next;
} EdgeNode;

static EdgeNode edges[10000];
static int head[MAX_NODES];
static int edge_cnt = 0;

static int id_to_index(Building *b, int count, int id) {
    for (int i = 0; i < count; i++) {
        if (b[i].id == id) return i;
    }
    return -1;
}

static void build_adj(Building *b_arr, int b_cnt, PathEdge *p_arr, int p_cnt) {
    edge_cnt = 0;
    for (int i = 0; i < b_cnt; i++) head[i] = -1;
    for (int i = 0; i < p_cnt; i++) {
        int u = id_to_index(b_arr, b_cnt, p_arr[i].source_id);
        int v = id_to_index(b_arr, b_cnt, p_arr[i].target_id);
        if (u != -1 && v != -1) {
            edges[edge_cnt].v = v;
            edges[edge_cnt].weight = p_arr[i].weight;
            edges[edge_cnt].edge_id = p_arr[i].id;
            edges[edge_cnt].next = head[u];
            head[u] = edge_cnt++;
            
            edges[edge_cnt].v = u;
            edges[edge_cnt].weight = p_arr[i].weight;
            edges[edge_cnt].edge_id = p_arr[i].id;
            edges[edge_cnt].next = head[v];
            head[v] = edge_cnt++;
        }
    }
}

char* calc_shortest_path(int src_id, int dest_id, Building *b, int b_c, PathEdge *p, int p_c) {
    build_adj(b, b_c, p, p_c);
    int src = id_to_index(b, b_c, src_id);
    int dest = id_to_index(b, b_c, dest_id);
    
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "type", "shortest_path");
    
    if (src == -1 || dest == -1) {
        cJSON_AddNumberToObject(root, "distance", -1);
        char *str = cJSON_PrintUnformatted(root);
        cJSON_Delete(root);
        return str;
    }
    
    double dist[MAX_NODES];
    int prev_edge[MAX_NODES];
    int prev_node[MAX_NODES];
    int visited[MAX_NODES];
    
    for (int i = 0; i < b_c; i++) {
        dist[i] = 1e9;
        prev_edge[i] = -1;
        prev_node[i] = -1;
        visited[i] = 0;
    }
    dist[src] = 0;
    
    for (int i = 0; i < b_c; i++) {
        int u = -1;
        double min_d = 1e9;
        for (int j = 0; j < b_c; j++) {
            if (!visited[j] && dist[j] < min_d) {
                min_d = dist[j];
                u = j;
            }
        }
        if (u == -1 || u == dest) break;
        visited[u] = 1;
        
        for (int e = head[u]; e != -1; e = edges[e].next) {
            int v = edges[e].v;
            if (!visited[v] && dist[u] + edges[e].weight < dist[v]) {
                dist[v] = dist[u] + edges[e].weight;
                prev_node[v] = u;
                prev_edge[v] = edges[e].edge_id;
            }
        }
    }
    
    if (dist[dest] == 1e9) {
        cJSON_AddNumberToObject(root, "distance", -1);
    } else {
        cJSON_AddNumberToObject(root, "distance", dist[dest]);
        cJSON *arr = cJSON_CreateArray();
        int curr = dest;
        int path_rev[MAX_NODES];
        int cnt = 0;
        while (curr != src && curr != -1) {
            path_rev[cnt++] = prev_edge[curr];
            curr = prev_node[curr];
        }
        for (int i = cnt - 1; i >= 0; i--) {
            cJSON_AddItemToArray(arr, cJSON_CreateNumber(path_rev[i]));
        }
        cJSON_AddItemToObject(root, "path_edges", arr);
    }
    
    char *str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return str;
}

// DFS all paths state
static int dfs_visited[MAX_NODES];
static int path_edges_dfs[MAX_NODES];
static cJSON *all_paths_arr;
static int total_paths;

static void dfs(int u, int dest, int depth, int max_depth) {
    if (total_paths >= 50) return; // Limit to 50 paths to avoid huge logic
    
    if (u == dest) {
        cJSON *p_arr = cJSON_CreateArray();
        for (int i = 0; i < depth; i++) {
            cJSON_AddItemToArray(p_arr, cJSON_CreateNumber(path_edges_dfs[i]));
        }
        cJSON_AddItemToArray(all_paths_arr, p_arr);
        total_paths++;
        return;
    }
    
    dfs_visited[u] = 1;
    for (int e = head[u]; e != -1; e = edges[e].next) {
        int v = edges[e].v;
        if (!dfs_visited[v]) {
            path_edges_dfs[depth] = edges[e].edge_id;
            dfs(v, dest, depth + 1, max_depth);
        }
    }
    dfs_visited[u] = 0;
}

char* calc_all_paths(int src_id, int dest_id, Building *b, int b_c, PathEdge *p, int p_c) {
    build_adj(b, b_c, p, p_c);
    int src = id_to_index(b, b_c, src_id);
    int dest = id_to_index(b, b_c, dest_id);
    
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "type", "all_paths");
    all_paths_arr = cJSON_CreateArray();
    total_paths = 0;
    
    if (src != -1 && dest != -1) {
        for (int i = 0; i < b_c; i++) dfs_visited[i] = 0;
        dfs(src, dest, 0, b_c);
    }
    
    cJSON_AddItemToObject(root, "paths", all_paths_arr);
    char *str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return str;
}

// Kruskal
int parent[MAX_NODES];
int find(int i) { if (parent[i] == i) return i; return parent[i] = find(parent[i]); }
void union_set(int i, int j) { parent[find(i)] = find(j); }
int cmp_p(const void *a, const void *b) {
    PathEdge *e1 = (PathEdge*)a;
    PathEdge *e2 = (PathEdge*)b;
    return (e1->weight > e2->weight) - (e1->weight < e2->weight);
}

char* calc_mst(Building *b, int b_c, PathEdge *p, int p_c) {
    cJSON *root = cJSON_CreateObject();
    cJSON_AddStringToObject(root, "type", "mst");
    cJSON *arr = cJSON_CreateArray();
    
    for (int i = 0; i < b_c; i++) parent[i] = i;
    
    PathEdge *sorted_p = malloc(sizeof(PathEdge) * p_c);
    memcpy(sorted_p, p, sizeof(PathEdge) * p_c);
    qsort(sorted_p, p_c, sizeof(PathEdge), cmp_p);
    
    double total_w = 0;
    for (int i = 0; i < p_c; i++) {
        int u = id_to_index(b, b_c, sorted_p[i].source_id);
        int v = id_to_index(b, b_c, sorted_p[i].target_id);
        if (u != -1 && v != -1 && find(u) != find(v)) {
            union_set(u, v);
            total_w += sorted_p[i].weight;
            cJSON_AddItemToArray(arr, cJSON_CreateNumber(sorted_p[i].id));
        }
    }
    free(sorted_p);
    
    cJSON_AddItemToObject(root, "edges", arr);
    cJSON_AddNumberToObject(root, "total_weight", total_w);
    
    char *str = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return str;
}
