#include "favorites_list.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

FavoritesList *favorites_create(void) {
    FavoritesList *list = (FavoritesList *)malloc(sizeof(FavoritesList));
    if (!list) {
        return NULL;
    }
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
    return list;
}

FavoriteNode *favorites_find(const FavoritesList *list, const char *place_name) {
    if (!list || !place_name) {
        return NULL;
    }
    FavoriteNode *curr = list->head;
    while (curr) {
        if (strcmp(curr->place_name, place_name) == 0) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

int favorites_add(FavoritesList *list, int place_id, const char *place_name) {
    if (!list || !place_name || place_name[0] == '\0') {
        return -1;
    }
    FavoriteNode *existing = favorites_find(list, place_name);
    if (existing) {
        existing->freq++;
        return 0;
    }
    FavoriteNode *node = (FavoriteNode *)malloc(sizeof(FavoriteNode));
    if (!node) {
        return -1;
    }
    node->place_id = place_id;
    strncpy(node->place_name, place_name, FAV_NAME_LEN - 1);
    node->place_name[FAV_NAME_LEN - 1] = '\0';
    node->freq = 1;
    node->prev = list->tail;
    node->next = NULL;

    if (list->tail) {
        list->tail->next = node;
    } else {
        list->head = node;
    }
    list->tail = node;
    list->size++;
    return 0;
}

int favorites_remove(FavoritesList *list, const char *place_name) {
    if (!list || !place_name) {
        return -1;
    }
    FavoriteNode *target = favorites_find(list, place_name);
    if (!target) {
        return -1;
    }
    if (target->prev) {
        target->prev->next = target->next;
    } else {
        list->head = target->next;
    }
    if (target->next) {
        target->next->prev = target->prev;
    } else {
        list->tail = target->prev;
    }
    free(target);
    list->size--;
    return 0;
}

int favorites_visit(FavoritesList *list, const char *place_name) {
    FavoriteNode *node = favorites_find(list, place_name);
    if (!node) {
        return -1;
    }
    node->freq++;
    return 0;
}

static int should_come_before(const FavoriteNode *a, const FavoriteNode *b) {
    if (a->freq != b->freq) {
        return a->freq > b->freq;
    }
    return a->place_id < b->place_id;
}

void favorites_sort_by_freq(FavoritesList *list) {
    if (!list || list->size < 2) {
        return;
    }
    /* 使用指针重连的插入排序，保持节点地址稳定且双向指针严格一致 */
    FavoriteNode *sorted_head = NULL;
    FavoriteNode *sorted_tail = NULL;
    FavoriteNode *curr = list->head;

    while (curr) {
        FavoriteNode *next = curr->next;
        curr->prev = NULL;
        curr->next = NULL;

        if (!sorted_head) {
            sorted_head = curr;
            sorted_tail = curr;
        } else if (should_come_before(curr, sorted_head)) {
            curr->next = sorted_head;
            sorted_head->prev = curr;
            sorted_head = curr;
        } else {
            FavoriteNode *scan = sorted_head;
            while (scan->next && !should_come_before(curr, scan->next)) {
                scan = scan->next;
            }
            curr->next = scan->next;
            curr->prev = scan;
            if (scan->next) {
                scan->next->prev = curr;
            } else {
                sorted_tail = curr;
            }
            scan->next = curr;
        }
        curr = next;
    }
    list->head = sorted_head;
    list->tail = sorted_tail;
}

void favorites_print(const FavoritesList *list) {
    if (!list || list->size == 0) {
        printf("当前收藏夹为空。\n");
        return;
    }
    printf("收藏夹共 %d 个地点：\n", list->size);
    const FavoriteNode *curr = list->head;
    int rank = 1;
    while (curr) {
        printf("  %d. %s (编号 %d) | 使用频率: %d 次\n",
               rank++, curr->place_name, curr->place_id, curr->freq);
        curr = curr->next;
    }
}

void favorites_free(FavoritesList *list) {
    if (!list) {
        return;
    }
    FavoriteNode *curr = list->head;
    while (curr) {
        FavoriteNode *next = curr->next;
        free(curr);
        curr = next;
    }
    free(list);
}
