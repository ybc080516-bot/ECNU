#ifndef FAVORITES_LIST_H
#define FAVORITES_LIST_H

#define FAV_NAME_LEN 64

/* 双向链表收藏夹节点 */
typedef struct FavoriteNode {
    int place_id;
    char place_name[FAV_NAME_LEN];
    int freq; /* 使用频率计数 */
    struct FavoriteNode *prev;
    struct FavoriteNode *next;
} FavoriteNode;

/* 双向链表收藏夹 */
typedef struct {
    FavoriteNode *head;
    FavoriteNode *tail;
    int size;
} FavoritesList;

/* 创建空收藏夹双向链表 */
FavoritesList *favorites_create(void);

/* 添加收藏地点（若已存在则使用频率 +1），成功返回 0，失败返回 -1 */
int favorites_add(FavoritesList *list, int place_id, const char *place_name);

/* 按地点名称删除收藏，成功返回 0，未找到返回 -1 */
int favorites_remove(FavoritesList *list, const char *place_name);

/* 按地点名称查找收藏节点 */
FavoriteNode *favorites_find(const FavoritesList *list, const char *place_name);

/* 记录一次访问（使用频率 +1），成功返回 0，未收藏返回 -1 */
int favorites_visit(FavoritesList *list, const char *place_name);

/* 按使用频率降序排序（频率相同按地点编号升序） */
void favorites_sort_by_freq(FavoritesList *list);

/* 正向遍历打印收藏夹 */
void favorites_print(const FavoritesList *list);

/* 释放双向链表全部节点及表头内存 */
void favorites_free(FavoritesList *list);

#endif /* FAVORITES_LIST_H */
