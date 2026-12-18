#include "activity_queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

ActivityQueue *activity_queue_create(int capacity) {
    if (capacity <= 0) {
        return NULL;
    }
    ActivityQueue *q = (ActivityQueue *)malloc(sizeof(ActivityQueue));
    if (!q) {
        return NULL;
    }
    q->items = (Activity *)malloc((size_t)capacity * sizeof(Activity));
    if (!q->items) {
        free(q);
        return NULL;
    }
    q->capacity = capacity;
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    return q;
}

int activity_queue_is_empty(const ActivityQueue *q) {
    return (!q || q->count == 0);
}

int activity_queue_is_full(const ActivityQueue *q) {
    return (q && q->count == q->capacity);
}

int activity_queue_enqueue(ActivityQueue *q, Activity act) {
    if (!q || activity_queue_is_full(q)) {
        return -1;
    }
    Activity *ordered = (Activity *)malloc(
        (size_t)(q->count + 1) * sizeof(Activity));
    if (!ordered) {
        return -1;
    }
    int n = q->count;
    for (int i = 0; i < q->count; i++) {
        int idx = (q->front + i) % q->capacity;
        ordered[i] = q->items[idx];
    }
    ordered[n++] = act;

    /* 临时数组排序后回填循环队列，保证 front/rear/count 在回绕后仍一致 */
    for (int i = 1; i < n; i++) {
        Activity key = ordered[i];
        int j = i - 1;
        while (j >= 0 &&
               strcmp(ordered[j].time_str, key.time_str) > 0) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = key;
    }
    for (int i = 0; i < n; i++) {
        int idx = (q->front + i) % q->capacity;
        q->items[idx] = ordered[i];
    }
    q->count++;
    q->rear = (q->front + q->count) % q->capacity;
    free(ordered);
    return 0;
}

int activity_queue_dequeue(ActivityQueue *q, Activity *out) {
    if (activity_queue_is_empty(q)) {
        return -1;
    }
    if (out) {
        *out = q->items[q->front];
    }
    q->front = (q->front + 1) % q->capacity;
    q->count--;
    q->rear = (q->front + q->count) % q->capacity;
    return 0;
}

int activity_queue_peek(const ActivityQueue *q, Activity *out) {
    if (activity_queue_is_empty(q)) {
        return -1;
    }
    if (out) {
        *out = q->items[q->front];
    }
    return 0;
}

void activity_queue_print_all(const ActivityQueue *q) {
    if (activity_queue_is_empty(q)) {
        printf("当前活动推送队列为空。\n");
        return;
    }
    printf("当前队列共 %d 条活动（按时间先后顺序）：\n", q->count);
    for (int i = 0; i < q->count; i++) {
        int idx = (q->front + i) % q->capacity;
        const Activity *a = &q->items[idx];
        printf("  [%d] %s | 地点: %s (编号 %d) | 时间: %s\n      简介: %s\n",
               a->id, a->title, a->location, a->place_id, a->time_str, a->desc);
    }
}

int activity_queue_filter_nearby(const ActivityQueue *q, const Graph *g,
                                 int user_place_id, int max_hops,
                                 Activity *out, int max_out) {
    if (!q || !g || !out || max_out <= 0 || max_hops < 0 || q->count == 0) {
        return 0;
    }
    if (user_place_id < 0 || user_place_id >= g->num_vertices) {
        return 0;
    }
    int *dist = (int *)malloc((size_t)g->num_vertices * sizeof(int));
    if (!dist) {
        return 0;
    }
    if (graph_bfs_distances(g, user_place_id, dist, g->num_vertices) != 0) {
        free(dist);
        return 0;
    }
    int matched = 0;
    for (int i = 0; i < q->count && matched < max_out; i++) {
        int idx = (q->front + i) % q->capacity;
        const Activity *a = &q->items[idx];
        if (a->place_id >= 0 && a->place_id < g->num_vertices) {
            int d = dist[a->place_id];
            if (d >= 0 && d <= max_hops) {
                out[matched++] = *a;
            }
        }
    }
    free(dist);
    return matched;
}

void activity_queue_free(ActivityQueue *q) {
    if (!q) {
        return;
    }
    free(q->items);
    free(q);
}
