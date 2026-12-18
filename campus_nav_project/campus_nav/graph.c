#include "graph.h"

#include <stdlib.h>

static int has_edge(const Graph *g, int u, int v) {
    const AdjNode *curr = g->adj_lists[u];
    while (curr) {
        if (curr->dest == v) {
            return 1;
        }
        curr = curr->next;
    }
    return 0;
}

static int add_directed_edge(Graph *g, int u, int v) {
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    if (!node) {
        return -1;
    }
    node->dest = v;
    node->next = g->adj_lists[u];
    g->adj_lists[u] = node;
    return 0;
}

Graph *graph_create(int initial_vertices) {
    if (initial_vertices < 0) {
        return NULL;
    }
    int cap = (initial_vertices > 0) ? initial_vertices : 8;
    Graph *g = (Graph *)malloc(sizeof(Graph));
    if (!g) {
        return NULL;
    }
    g->adj_lists = (AdjNode **)calloc((size_t)cap, sizeof(AdjNode *));
    if (!g->adj_lists) {
        free(g);
        return NULL;
    }
    g->num_vertices = initial_vertices;
    g->capacity = cap;
    g->num_edges = 0;
    return g;
}

int graph_ensure_vertices(Graph *g, int vertex_count) {
    if (!g || vertex_count < 0) {
        return -1;
    }
    if (vertex_count <= g->num_vertices) {
        return 0;
    }
    if (vertex_count > g->capacity) {
        int new_cap = g->capacity;
        while (new_cap < vertex_count) {
            new_cap *= 2;
        }
        AdjNode **new_lists = (AdjNode **)realloc(
            g->adj_lists, (size_t)new_cap * sizeof(AdjNode *));
        if (!new_lists) {
            return -1;
        }
        for (int i = g->capacity; i < new_cap; i++) {
            new_lists[i] = NULL;
        }
        g->adj_lists = new_lists;
        g->capacity = new_cap;
    }
    g->num_vertices = vertex_count;
    return 0;
}

int graph_add_edge(Graph *g, int u, int v) {
    if (!g || u < 0 || v < 0 || u == v) {
        return -1;
    }
    int needed = (u > v ? u : v) + 1;
    if (graph_ensure_vertices(g, needed) != 0) {
        return -1;
    }
    if (has_edge(g, u, v)) {
        return 0;
    }
    if (add_directed_edge(g, u, v) != 0) {
        return -1;
    }
    if (add_directed_edge(g, v, u) != 0) {
        /* 回滚 u->v 边，保持无向图一致性 */
        AdjNode *tmp = g->adj_lists[u];
        g->adj_lists[u] = tmp->next;
        free(tmp);
        return -1;
    }
    g->num_edges++;
    return 0;
}

int graph_bfs_distances(const Graph *g, int start, int *dist_out, int max_nodes) {
    if (!g || !dist_out || start < 0 || start >= g->num_vertices ||
        max_nodes < g->num_vertices) {
        return -1;
    }
    int n = g->num_vertices;
    int *queue = (int *)malloc((size_t)n * sizeof(int));
    if (!queue) {
        return -1;
    }
    for (int i = 0; i < n; i++) {
        dist_out[i] = -1;
    }
    int front = 0;
    int rear = 0;
    dist_out[start] = 0;
    queue[rear++] = start;

    while (front < rear) {
        int curr = queue[front++];
        const AdjNode *edge = g->adj_lists[curr];
        while (edge) {
            int next = edge->dest;
            if (dist_out[next] == -1) {
                dist_out[next] = dist_out[curr] + 1;
                queue[rear++] = next;
            }
            edge = edge->next;
        }
    }
    free(queue);
    return 0;
}

int graph_bfs_shortest_path(const Graph *g, int start, int target,
                            int *path_out, int max_path_len, int *dist_out) {
    if (dist_out) {
        *dist_out = -1;
    }
    if (!g || !path_out || !dist_out || max_path_len <= 0) {
        return -2;
    }
    if (start < 0 || start >= g->num_vertices ||
        target < 0 || target >= g->num_vertices) {
        return -2;
    }
    if (start == target) {
        path_out[0] = start;
        *dist_out = 0;
        return 0;
    }

    int n = g->num_vertices;
    int *visited = (int *)calloc((size_t)n, sizeof(int));
    int *parent = (int *)malloc((size_t)n * sizeof(int));
    int *queue = (int *)malloc((size_t)n * sizeof(int));
    if (!visited || !parent || !queue) {
        free(visited);
        free(parent);
        free(queue);
        return -2;
    }
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }

    int front = 0;
    int rear = 0;
    int found = 0;
    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int curr = queue[front++];
        if (curr == target) {
            found = 1;
            break;
        }
        const AdjNode *edge = g->adj_lists[curr];
        while (edge) {
            int next = edge->dest;
            if (!visited[next]) {
                visited[next] = 1;
                parent[next] = curr;
                queue[rear++] = next;
            }
            edge = edge->next;
        }
    }

    int ret = -1;
    if (found) {
        int path_len = 0;
        for (int v = target; v != -1; v = parent[v]) {
            path_len++;
        }
        if (path_len > max_path_len) {
            ret = -2;
        } else {
            int idx = path_len - 1;
            for (int v = target; v != -1; v = parent[v]) {
                path_out[idx--] = v;
            }
            *dist_out = path_len - 1;
            ret = 0;
        }
    }

    free(visited);
    free(parent);
    free(queue);
    return ret;
}

void graph_free(Graph *g) {
    if (!g) {
        return;
    }
    for (int i = 0; i < g->num_vertices; i++) {
        AdjNode *curr = g->adj_lists[i];
        while (curr) {
            AdjNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(g->adj_lists);
    free(g);
}
