#ifndef PLACE_HASH_H
#define PLACE_HASH_H

#define PLACE_NAME_LEN 64
#define PLACE_ZONE_LEN 32
#define PLACE_DESC_LEN 256
#define DEFAULT_HASH_BUCKETS 13

/* 地点信息结构体 */
typedef struct {
    int id;
    char name[PLACE_NAME_LEN];
    char zone[PLACE_ZONE_LEN];
    char desc[PLACE_DESC_LEN];
} Place;

/* 链地址法哈希桶链表节点 */
typedef struct PlaceNode {
    Place data;
    struct PlaceNode *next;
} PlaceNode;

/* 地点哈希表（含链地址法哈希桶 + 按编号排序数组用于二分查找与范围查询） */
typedef struct {
    PlaceNode **buckets;
    int bucket_count;
    int size;
    Place **sorted_by_id;
    int sorted_cap;
} PlaceHashTable;

/* 创建地点哈希表，bucket_count <= 0 时默认使用素数 13 */
PlaceHashTable *place_hash_create(int bucket_count);

/* 除留余数法哈希函数：逐字节编码求和后对素数 m 取余 */
int place_hash_func(const char *name, int bucket_count);

/* 插入地点（若名称已存在则更新信息），成功返回 0，失败返回 -1 */
int place_hash_insert(PlaceHashTable *ht, Place p);

/* 按地点名称精确查找（哈希表 O(1) 平均复杂度） */
const Place *place_hash_find(const PlaceHashTable *ht, const char *name);

/* 按地点编号二分查找（有序数组 O(log n)） */
const Place *place_hash_find_by_id(const PlaceHashTable *ht, int id);

/* 按编号范围 [min_id, max_id] 查询地点（二分定位下界后顺序扫描），返回命中数 */
int place_hash_range_query(const PlaceHashTable *ht, int min_id, int max_id,
                           const Place **out, int max_out);

/* 打印哈希表分布与冲突统计信息 */
void place_hash_print_stats(const PlaceHashTable *ht);

/* 释放哈希表及其所有链表节点与排序数组 */
void place_hash_free(PlaceHashTable *ht);

#endif /* PLACE_HASH_H */
