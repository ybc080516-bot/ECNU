#include "history_stack.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HistoryStack *history_stack_create(int max_capacity) {
    if (max_capacity <= 0) {
        return NULL;
    }
    HistoryStack *s = (HistoryStack *)malloc(sizeof(HistoryStack));
    if (!s) {
        return NULL;
    }
    s->items = (HistoryRecord *)malloc((size_t)max_capacity * sizeof(HistoryRecord));
    if (!s->items) {
        free(s);
        return NULL;
    }
    s->capacity = max_capacity;
    s->count = 0;
    return s;
}

int history_stack_is_empty(const HistoryStack *s) {
    return (!s || s->count == 0);
}

int history_stack_size(const HistoryStack *s) {
    return s ? s->count : 0;
}

int history_stack_push(HistoryStack *s, int place_id, const char *place_name) {
    if (!s || !place_name) {
        return -1;
    }
    if (s->count == s->capacity) {
        /* 栈满时丢弃栈底（index 0）最早记录，保持最近 capacity 条 */
        memmove(&s->items[0], &s->items[1],
                (size_t)(s->capacity - 1) * sizeof(HistoryRecord));
        s->count--;
    }
    HistoryRecord *slot = &s->items[s->count++];
    slot->place_id = place_id;
    strncpy(slot->place_name, place_name, HISTORY_NAME_LEN - 1);
    slot->place_name[HISTORY_NAME_LEN - 1] = '\0';
    return 0;
}

int history_stack_pop(HistoryStack *s, HistoryRecord *out) {
    if (history_stack_is_empty(s)) {
        return -1;
    }
    s->count--;
    if (out) {
        *out = s->items[s->count];
    }
    return 0;
}

int history_stack_top(const HistoryStack *s, HistoryRecord *out) {
    if (history_stack_is_empty(s)) {
        return -1;
    }
    if (out) {
        *out = s->items[s->count - 1];
    }
    return 0;
}

void history_stack_print(const HistoryStack *s) {
    if (history_stack_is_empty(s)) {
        printf("当前访问历史为空。\n");
        return;
    }
    printf("访问历史（共 %d/%d 条，从最近到最早）：\n", s->count, s->capacity);
    for (int i = s->count - 1; i >= 0; i--) {
        printf("  %s[%d] %s (编号 %d)\n",
               (i == s->count - 1) ? "-> " : "   ",
               s->count - i,
               s->items[i].place_name,
               s->items[i].place_id);
    }
}

void history_stack_free(HistoryStack *s) {
    if (!s) {
        return;
    }
    free(s->items);
    free(s);
}
