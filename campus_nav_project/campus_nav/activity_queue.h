#ifndef ACTIVITY_QUEUE_H
#define ACTIVITY_QUEUE_H

#include "graph.h"

#define ACT_TITLE_LEN 96
#define ACT_LOC_LEN 64
#define ACT_TIME_LEN 32
#define ACT_DESC_LEN 160

/* 校园活动通知结构体 */
typedef struct {
    int id;
    char title[ACT_TITLE_LEN];
    char location[ACT_LOC_LEN];
    int place_id;
    char time_str[ACT_TIME_LEN]; /* 格式如 "2026-12-18 14:00"，支持字典序按时间排序 */
    char desc[ACT_DESC_LEN];
} Activity;

/* 基于循环队列的活动推送队列 */
typedef struct {
    Activity *items;
    int capacity;
    int front;
    int rear;
    int count;
} ActivityQueue;

/* 创建容量为 capacity 的循环队列 */
ActivityQueue *activity_queue_create(int capacity);

int activity_queue_is_empty(const ActivityQueue *q);
int activity_queue_is_full(const ActivityQueue *q);

/* 按时间顺序入队（FIFO 队列维持时间先后次序），成功返回 0，队满或非法返回 -1 */
int activity_queue_enqueue(ActivityQueue *q, Activity act);

/* 出队最早的活动通知，成功返回 0，队空返回 -1 */
int activity_queue_dequeue(ActivityQueue *q, Activity *out);

/* 查看队首活动不出队，成功返回 0，队空返回 -1 */
int activity_queue_peek(const ActivityQueue *q, Activity *out);

/* 打印当前队列中的所有活动 */
void activity_queue_print_all(const ActivityQueue *q);

/*
 * 根据用户当前位置筛选附近活动：
 *   g: 校园道路图（用于 BFS 计算最短跳数）
 *   user_place_id: 用户当前所在地点编号
 *   max_hops: 最大可达边数阈值（如 2 表示 2 步可达范围内）
 *   out/max_out: 输出数组及其容量
 * 返回符合条件的附近活动数量
 */
int activity_queue_filter_nearby(const ActivityQueue *q, const Graph *g,
                                 int user_place_id, int max_hops,
                                 Activity *out, int max_out);

/* 释放活动队列内存 */
void activity_queue_free(ActivityQueue *q);

#endif /* ACTIVITY_QUEUE_H */
