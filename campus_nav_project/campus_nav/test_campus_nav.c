#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "activity_queue.h"
#include "favorites_list.h"
#include "graph.h"
#include "history_stack.h"
#include "place_hash.h"

static int g_passed = 0;

static void report_pass(const char *name) {
    g_passed++;
    printf("[PASS] %s\n", name);
}

/* ---------- 模块1：地点哈希表 + 排序数组 ---------- */
static void test_place_hash(void) {
    PlaceHashTable *ht = place_hash_create(13);
    assert(ht != NULL);

    /* 用例 1.1：正常插入与名称精确查找 + 二分按编号查找 */
    Place p1 = {0, "正门", "南侧", "学校正门"};
    Place p2 = {3, "图书馆", "中心区", "主图书馆"};
    Place p3 = {5, "理科大楼", "学术区", "实验大楼"};
    assert(place_hash_insert(ht, p1) == 0);
    assert(place_hash_insert(ht, p2) == 0);
    assert(place_hash_insert(ht, p3) == 0);

    const Place *found = place_hash_find(ht, "图书馆");
    assert(found != NULL && found->id == 3);
    assert(place_hash_find(ht, "不存在的建筑") == NULL);

    const Place *by_id = place_hash_find_by_id(ht, 5);
    assert(by_id != NULL && strcmp(by_id->name, "理科大楼") == 0);
    assert(place_hash_find_by_id(ht, 99) == NULL);
    report_pass("TC-1.1 哈希表精确查找与排序数组二分查找");

    /* 用例 1.2：链地址法冲突处理（构造相同字节和的 ASCII 名称） + 范围查询 */
    Place c1 = {10, "ab", "测试区", "冲突节点1"};
    Place c2 = {11, "ba", "测试区", "冲突节点2"};
    assert(place_hash_func("ab", 13) == place_hash_func("ba", 13));
    assert(place_hash_insert(ht, c1) == 0);
    assert(place_hash_insert(ht, c2) == 0);
    assert(place_hash_find(ht, "ab") != NULL);
    assert(place_hash_find(ht, "ba") != NULL);

    const Place *range_out[10];
    int cnt = place_hash_range_query(ht, 3, 10, range_out, 10);
    assert(cnt == 3); /* id: 3, 5, 10 */
    assert(range_out[0]->id == 3 && range_out[1]->id == 5 && range_out[2]->id == 10);
    report_pass("TC-1.2 哈希冲突链地址法与编号范围查询");

    place_hash_free(ht);
}

/* ---------- 模块2：动态邻接表图 + BFS 最短路径 ---------- */
static void test_graph_bfs(void) {
    Graph *g = graph_create(4);
    assert(g != NULL);

    /* 用例 2.1：动态扩容 + 最短路径查找 */
    assert(graph_add_edge(g, 0, 1) == 0);
    assert(graph_add_edge(g, 1, 2) == 0);
    assert(graph_add_edge(g, 0, 3) == 0);
    assert(graph_add_edge(g, 3, 4) == 0); /* 触发动态扩容：从 4 扩展到 >=5 */
    assert(graph_add_edge(g, 4, 2) == 0);
    assert(g->num_vertices >= 5);

    int path[10];
    int dist = -1;
    /* 0 -> 1 -> 2 长度 2，优于 0 -> 3 -> 4 -> 2 长度 3 */
    assert(graph_bfs_shortest_path(g, 0, 2, path, 10, &dist) == 0);
    assert(dist == 2);
    assert(path[0] == 0 && path[1] == 1 && path[2] == 2);
    report_pass("TC-2.1 动态邻接表扩容与 BFS 最短路径");

    /* 用例 2.2：不可达顶点与同一点边界处理 */
    assert(graph_ensure_vertices(g, 7) == 0); /* 顶点 6 孤立 */
    assert(graph_bfs_shortest_path(g, 0, 6, path, 10, &dist) == -1);
    assert(dist == -1);
    assert(graph_bfs_shortest_path(g, 2, 2, path, 10, &dist) == 0);
    assert(dist == 0 && path[0] == 2);
    report_pass("TC-2.2 BFS 不可达判定与起终点重合边界");

    graph_free(g);
}

/* ---------- 模块3：活动推送循环队列 ---------- */
static void test_activity_queue(void) {
    ActivityQueue *q = activity_queue_create(3);
    assert(q != NULL);

    /* 用例 3.1：乱序入队后按时间顺序出队 + 循环复用验证 */
    Activity a1 = {1, "讲座B", "图书馆", 1, "2026-12-19 14:00", "较晚"};
    Activity a2 = {2, "讲座A", "正门", 0, "2026-12-18 10:00", "最早"};
    Activity a3 = {3, "讲座C", "体育馆", 3, "2026-12-20 09:00", "最晚"};
    assert(activity_queue_enqueue(q, a1) == 0);
    assert(activity_queue_enqueue(q, a2) == 0);
    assert(activity_queue_enqueue(q, a3) == 0);
    assert(activity_queue_is_full(q));
    assert(activity_queue_enqueue(q, a1) == -1); /* 队满拒绝 */

    Activity out;
    assert(activity_queue_dequeue(q, &out) == 0);
    assert(out.id == 2); /* 最早活动先出队 */

    /* 循环队列再次入队 */
    Activity a4 = {4, "讲座D", "食堂", 2, "2026-12-21 12:00", "新活动"};
    assert(activity_queue_enqueue(q, a4) == 0);
    assert(q->count == 3);
    assert(activity_queue_dequeue(q, &out) == 0);
    assert(out.id == 1); /* 剩余队列按时间顺序继续出队 */
    assert(activity_queue_dequeue(q, &out) == 0);
    assert(out.id == 3);
    assert(activity_queue_dequeue(q, &out) == 0);
    assert(out.id == 4);
    assert(activity_queue_is_empty(q));
    assert(activity_queue_enqueue(q, a1) == 0);
    assert(activity_queue_enqueue(q, a3) == 0);
    assert(activity_queue_enqueue(q, a4) == 0);
    report_pass("TC-3.1 循环队列按时间入队/出队与队满边界");

    /* 用例 3.2：根据用户当前位置筛选附近活动 */
    Graph *g = graph_create(4);
    graph_add_edge(g, 0, 1);
    graph_add_edge(g, 1, 2);
    graph_add_edge(g, 2, 3);
    /* 当前队列含 place_id: 1 (14:00), 3 (09:00), 2 (12:00) */
    Activity near[5];
    int n = activity_queue_filter_nearby(q, g, 0, 2, near, 5);
    assert(n == 2); /* 编号 1 (1跳) 和 2 (2跳) 在范围内，编号 3 (3跳) 被过滤 */
    assert(near[0].place_id == 1 && near[1].place_id == 2);
    report_pass("TC-3.2 基于 BFS 距离筛选附近活动");

    graph_free(g);
    activity_queue_free(q);
}

/* ---------- 模块4：有界访问历史栈 ---------- */
static void test_history_stack(void) {
    HistoryStack *s = history_stack_create(3);
    assert(s != NULL);

    /* 用例 4.1：压栈、查看栈顶与撤销出栈 */
    assert(history_stack_push(s, 0, "正门") == 0);
    assert(history_stack_push(s, 1, "思群堂") == 0);
    HistoryRecord rec;
    assert(history_stack_top(s, &rec) == 0 && strcmp(rec.place_name, "思群堂") == 0);
    assert(history_stack_pop(s, &rec) == 0 && strcmp(rec.place_name, "思群堂") == 0);
    assert(history_stack_top(s, &rec) == 0 && strcmp(rec.place_name, "正门") == 0);
    report_pass("TC-4.1 访问历史栈 push/top/pop 操作");

    /* 用例 4.2：超出最大容量自动丢弃最早记录 */
    assert(history_stack_push(s, 2, "办公楼") == 0);
    assert(history_stack_push(s, 3, "图书馆") == 0);
    assert(history_stack_push(s, 4, "教书院") == 0); /* 触发丢弃“正门” */
    assert(history_stack_size(s) == 3);
    assert(history_stack_pop(s, &rec) == 0 && strcmp(rec.place_name, "教书院") == 0);
    assert(history_stack_pop(s, &rec) == 0 && strcmp(rec.place_name, "图书馆") == 0);
    assert(history_stack_pop(s, &rec) == 0 && strcmp(rec.place_name, "办公楼") == 0);
    assert(history_stack_pop(s, &rec) == -1); /* 栈空保护 */
    report_pass("TC-4.2 超出最大历史记录数自动丢弃最早记录");

    history_stack_free(s);
}

/* ---------- 模块5：收藏夹双向链表 ---------- */
static void test_favorites_list(void) {
    FavoritesList *fav = favorites_create();
    assert(fav != NULL);

    /* 用例 5.1：动态添加、查找、删除（含首尾/中间节点） */
    assert(favorites_add(fav, 3, "图书馆") == 0);
    assert(favorites_add(fav, 7, "河西食堂") == 0);
    assert(favorites_add(fav, 5, "理科大楼") == 0);
    assert(favorites_find(fav, "河西食堂") != NULL);
    assert(favorites_remove(fav, "河西食堂") == 0);
    assert(favorites_find(fav, "河西食堂") == NULL);
    assert(favorites_remove(fav, "不存在") == -1);
    assert(fav->size == 2);
    report_pass("TC-5.1 双向链表动态增删查");

    /* 用例 5.2：按使用频率降序排序 + 双向指针完整性校验 */
    assert(favorites_add(fav, 8, "华闵食堂") == 0);
    favorites_visit(fav, "理科大楼");
    favorites_visit(fav, "理科大楼"); /* freq = 3 */
    favorites_visit(fav, "华闵食堂"); /* freq = 2 */
    /* 图书馆 freq = 1 */
    favorites_sort_by_freq(fav);

    assert(strcmp(fav->head->place_name, "理科大楼") == 0);
    assert(strcmp(fav->head->next->place_name, "华闵食堂") == 0);
    assert(strcmp(fav->tail->place_name, "图书馆") == 0);
    /* 反向指针校验 */
    assert(fav->tail->prev == fav->head->next);
    assert(fav->head->next->prev == fav->head);
    assert(fav->head->prev == NULL && fav->tail->next == NULL);
    report_pass("TC-5.2 双向链表按使用频率排序与指针一致性");

    favorites_free(fav);
}

int main(void) {
    printf("=== 开始执行校园智能导航系统单元测试 ===\n");
    test_place_hash();
    test_graph_bfs();
    test_activity_queue();
    test_history_stack();
    test_favorites_list();
    printf("=== 全部测试完成，共通过 %d / 10 个测试用例 ===\n", g_passed);
    return 0;
}
