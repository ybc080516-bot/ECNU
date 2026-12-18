#include "place_hash.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int ensure_sorted_capacity(PlaceHashTable *ht) {
    if (ht->size < ht->sorted_cap) {
        return 0;
    }
    int new_cap = (ht->sorted_cap == 0) ? 16 : ht->sorted_cap * 2;
    Place **new_arr = (Place **)realloc(ht->sorted_by_id,
                                       (size_t)new_cap * sizeof(Place *));
    if (!new_arr) {
        return -1;
    }
    ht->sorted_by_id = new_arr;
    ht->sorted_cap = new_cap;
    return 0;
}

static void insert_into_sorted_by_id(PlaceHashTable *ht, Place *ptr) {
    int i = ht->size;
    while (i > 0 && ht->sorted_by_id[i - 1]->id > ptr->id) {
        ht->sorted_by_id[i] = ht->sorted_by_id[i - 1];
        i--;
    }
    ht->sorted_by_id[i] = ptr;
}

static void resort_by_id(PlaceHashTable *ht) {
    /* 插入排序维护少量校园地点有序数组，原地重排避免悬空指针 */
    for (int i = 1; i < ht->size; i++) {
        Place *key = ht->sorted_by_id[i];
        int j = i - 1;
        while (j >= 0 && ht->sorted_by_id[j]->id > key->id) {
            ht->sorted_by_id[j + 1] = ht->sorted_by_id[j];
            j--;
        }
        ht->sorted_by_id[j + 1] = key;
    }
}

PlaceHashTable *place_hash_create(int bucket_count) {
    if (bucket_count <= 0) {
        bucket_count = DEFAULT_HASH_BUCKETS;
    }
    PlaceHashTable *ht = (PlaceHashTable *)malloc(sizeof(PlaceHashTable));
    if (!ht) {
        return NULL;
    }
    ht->buckets = (PlaceNode **)calloc((size_t)bucket_count, sizeof(PlaceNode *));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }
    ht->bucket_count = bucket_count;
    ht->size = 0;
    ht->sorted_by_id = NULL;
    ht->sorted_cap = 0;
    return ht;
}

int place_hash_func(const char *name, int bucket_count) {
    if (!name || bucket_count <= 0) {
        return 0;
    }
    unsigned long sum = 0;
    const unsigned char *p = (const unsigned char *)name;
    while (*p) {
        sum += (unsigned long)(*p);
        p++;
    }
    return (int)(sum % (unsigned long)bucket_count);
}

int place_hash_insert(PlaceHashTable *ht, Place p) {
    if (!ht || p.name[0] == '\0') {
        return -1;
    }
    int idx = place_hash_func(p.name, ht->bucket_count);
    PlaceNode *curr = ht->buckets[idx];
    while (curr) {
        if (strcmp(curr->data.name, p.name) == 0) {
            curr->data = p;
            resort_by_id(ht);
            return 0;
        }
        curr = curr->next;
    }

    if (ensure_sorted_capacity(ht) != 0) {
        return -1;
    }
    PlaceNode *node = (PlaceNode *)malloc(sizeof(PlaceNode));
    if (!node) {
        return -1;
    }
    node->data = p;
    /* 头插法加入冲突链 */
    node->next = ht->buckets[idx];
    ht->buckets[idx] = node;

    insert_into_sorted_by_id(ht, &node->data);
    ht->size++;
    return 0;
}

const Place *place_hash_find(const PlaceHashTable *ht, const char *name) {
    if (!ht || !name || name[0] == '\0') {
        return NULL;
    }
    int idx = place_hash_func(name, ht->bucket_count);
    const PlaceNode *curr = ht->buckets[idx];
    while (curr) {
        if (strcmp(curr->data.name, name) == 0) {
            return &curr->data;
        }
        curr = curr->next;
    }
    return NULL;
}

const Place *place_hash_find_by_id(const PlaceHashTable *ht, int id) {
    if (!ht || ht->size == 0) {
        return NULL;
    }
    int left = 0;
    int right = ht->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        int mid_id = ht->sorted_by_id[mid]->id;
        if (mid_id == id) {
            return ht->sorted_by_id[mid];
        } else if (mid_id < id) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return NULL;
}

int place_hash_range_query(const PlaceHashTable *ht, int min_id, int max_id,
                           const Place **out, int max_out) {
    if (!ht || !out || max_out <= 0 || min_id > max_id || ht->size == 0) {
        return 0;
    }
    /* 二分查找第一个 >= min_id 的位置 */
    int left = 0;
    int right = ht->size;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (ht->sorted_by_id[mid]->id < min_id) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    int count = 0;
    for (int i = left; i < ht->size && ht->sorted_by_id[i]->id <= max_id; i++) {
        if (count >= max_out) {
            break;
        }
        out[count++] = ht->sorted_by_id[i];
    }
    return count;
}

void place_hash_print_stats(const PlaceHashTable *ht) {
    if (!ht) {
        return;
    }
    int used_buckets = 0;
    int max_chain = 0;
    int total_collisions = 0;
    printf("[哈希表统计] 桶数 m=%d，地点总数=%d\n", ht->bucket_count, ht->size);
    for (int i = 0; i < ht->bucket_count; i++) {
        int len = 0;
        const PlaceNode *curr = ht->buckets[i];
        while (curr) {
            len++;
            curr = curr->next;
        }
        if (len > 0) {
            used_buckets++;
            if (len > 1) {
                total_collisions += (len - 1);
            }
            if (len > max_chain) {
                max_chain = len;
            }
        }
    }
    printf("  非空桶数=%d，装填因子=%.2f，冲突次数=%d，最长冲突链=%d\n",
           used_buckets,
           (double)ht->size / (double)ht->bucket_count,
           total_collisions,
           max_chain);
}

void place_hash_free(PlaceHashTable *ht) {
    if (!ht) {
        return;
    }
    for (int i = 0; i < ht->bucket_count; i++) {
        PlaceNode *curr = ht->buckets[i];
        while (curr) {
            PlaceNode *next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(ht->buckets);
    free(ht->sorted_by_id);
    free(ht);
}
