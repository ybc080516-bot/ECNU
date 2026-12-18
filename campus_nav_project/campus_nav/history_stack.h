#ifndef HISTORY_STACK_H
#define HISTORY_STACK_H

#define HISTORY_NAME_LEN 64

/* 单条访问历史记录 */
typedef struct {
    int place_id;
    char place_name[HISTORY_NAME_LEN];
} HistoryRecord;

/* 有界访问历史栈（超出 max_capacity 时自动丢弃最早记录） */
typedef struct {
    HistoryRecord *items;
    int capacity;
    int count;
} HistoryStack;

/* 创建最大容量为 max_capacity 的历史记录栈 */
HistoryStack *history_stack_create(int max_capacity);

int history_stack_is_empty(const HistoryStack *s);
int history_stack_size(const HistoryStack *s);

/* 压栈记录新访问地点；若已满则自动丢弃栈底最早记录 */
int history_stack_push(HistoryStack *s, int place_id, const char *place_name);

/* 出栈（撤销/后退），成功返回 0，栈空返回 -1 */
int history_stack_pop(HistoryStack *s, HistoryRecord *out);

/* 查看栈顶（当前所在地点），成功返回 0，栈空返回 -1 */
int history_stack_top(const HistoryStack *s, HistoryRecord *out);

/* 按从最近到最早的顺序打印访问历史 */
void history_stack_print(const HistoryStack *s);

/* 释放访问历史栈内存 */
void history_stack_free(HistoryStack *s);

#endif /* HISTORY_STACK_H */
