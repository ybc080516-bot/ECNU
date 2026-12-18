#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "activity_queue.h"
#include "favorites_list.h"
#include "graph.h"
#include "history_stack.h"
#include "place_hash.h"

#define MAX_HISTORY_RECORDS 5
#define ACTIVITY_QUEUE_CAP 16
#define INPUT_BUF_LEN 128

static void trim_newline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[--len] = '\0';
    }
}

static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(buf, (int)size, stdin)) {
        trim_newline(buf);
    } else {
        buf[0] = '\0';
    }
}

static int read_int(const char *prompt, int *out) {
    char buf[INPUT_BUF_LEN];
    read_line(prompt, buf, sizeof(buf));
    if (buf[0] == '\0') {
        return -1;
    }
    char *endptr = NULL;
    long val = strtol(buf, &endptr, 10);
    if (endptr == buf || *endptr != '\0') {
        return -1;
    }
    *out = (int)val;
    return 0;
}

static void init_campus_data(PlaceHashTable *ht, Graph *g, ActivityQueue *aq,
                             HistoryStack *hs, FavoritesList *fav) {
    const Place places[] = {
        {0, "正门", "校园南侧", "华东师范大学中山北路校区正门（丽娃路入口）。"},
        {1, "思群堂", "中心区", "标志性历史礼堂，常用于校级大会与文艺演出。"},
        {2, "办公楼", "中心区", "学校行政办公与新生报到咨询综合楼。"},
        {3, "图书馆", "学术核心区", "主图书馆，提供阅览、研讨室及文献检索服务。"},
        {4, "教书院", "教学区", "主要本科公共教学楼，新生通识课程集中地。"},
        {5, "理科大楼", "学术核心区", "理工学院实验与教学大楼，计算机实验中心所在。"},
        {6, "丽娃河畔", "景观休闲区", "校园标志性河流与步道，适合晨读散步。"},
        {7, "河西食堂", "生活区", "大型学生食堂，风味窗口与夜宵选择丰富。"},
        {8, "华闵食堂", "生活区", "近宿舍区的综合食堂，提供各地特色餐饮。"},
        {9, "大学生活动中心", "文体区", "社团招新、讲座与学生活动主阵地。"},
        {10, "体育馆", "文体区", "室内综合体育馆，含羽毛球、篮球及体测场地。"},
        {11, "校医院", "生活保障区", "提供校园门急诊、医保咨询与新生体检服务。"}
    };
    int num_places = (int)(sizeof(places) / sizeof(places[0]));
    for (int i = 0; i < num_places; i++) {
        place_hash_insert(ht, places[i]);
    }

    graph_ensure_vertices(g, num_places);
    const int edges[][2] = {
        {0, 1}, {0, 6}, {1, 2}, {1, 6}, {2, 3}, {2, 4},
        {3, 4}, {3, 5}, {4, 7}, {5, 6}, {5, 9}, {6, 9},
        {7, 8}, {7, 11}, {8, 10}, {9, 10}, {8, 11}
    };
    int num_edges = (int)(sizeof(edges) / sizeof(edges[0]));
    for (int i = 0; i < num_edges; i++) {
        graph_add_edge(g, edges[i][0], edges[i][1]);
    }

    /* 刻意打乱入队顺序，验证循环队列按时间先后排列 */
    const Activity acts[] = {
        {102, "新生社团嘉年华", "大学生活动中心", 9, "2026-12-19 14:00",
         "全校百余社团现场招新与互动体验。"},
        {101, "新生图书馆导览", "图书馆", 3, "2026-12-18 15:00",
         "讲解文献检索、借阅规则与自习预约。"},
        {104, "冬季趣味运动会", "体育馆", 10, "2026-12-20 09:30",
         "包含拔河、接力与羽毛球体验赛。"},
        {103, "数据结构答疑沙龙", "理科大楼", 5, "2026-12-19 18:30",
         "助教团队现场讲解图算法与哈希表实验。"},
        {105, "校园健康科普讲座", "校医院", 11, "2026-12-21 10:00",
         "冬季流感防护与校园医保报销指南。"}
    };
    int num_acts = (int)(sizeof(acts) / sizeof(acts[0]));
    for (int i = 0; i < num_acts; i++) {
        activity_queue_enqueue(aq, acts[i]);
    }

    /* 初始化默认位置与常用收藏 */
    history_stack_push(hs, 0, "正门");
    favorites_add(fav, 3, "图书馆");
    favorites_visit(fav, "图书馆");
    favorites_add(fav, 7, "河西食堂");
    favorites_add(fav, 5, "理科大楼");
    favorites_visit(fav, "理科大楼");
    favorites_visit(fav, "理科大楼");
}

static void print_place_detail(const Place *p) {
    printf("  编号: %d\n  名称: %s\n  区域: %s\n  简介: %s\n",
           p->id, p->name, p->zone, p->desc);
}

static void handle_place_query(PlaceHashTable *ht, HistoryStack *hs,
                               FavoritesList *fav) {
    printf("\n--- 地点查询（哈希表 + 排序数组）---\n");
    printf("  1. 按名称精确查询（哈希表 O(1)）\n");
    printf("  2. 按编号二分查询（排序数组 O(log n)）\n");
    printf("  3. 按编号范围查询（二分定位下界）\n");
    printf("  4. 查看哈希表冲突统计\n");
    int sub = 0;
    if (read_int("请选择子功能：", &sub) != 0) {
        printf("输入无效。\n");
        return;
    }

    if (sub == 1) {
        char name[INPUT_BUF_LEN];
        read_line("请输入地点名称：", name, sizeof(name));
        const Place *p = place_hash_find(ht, name);
        if (!p) {
            printf("未找到地点“%s”。\n", name);
            return;
        }
        printf("查询成功（哈希桶索引 %d）：\n",
               place_hash_func(name, ht->bucket_count));
        print_place_detail(p);
        history_stack_push(hs, p->id, p->name);
        favorites_visit(fav, p->name);
    } else if (sub == 2) {
        int id = 0;
        if (read_int("请输入地点编号：", &id) != 0) {
            printf("编号格式无效。\n");
            return;
        }
        const Place *p = place_hash_find_by_id(ht, id);
        if (!p) {
            printf("未找到编号为 %d 的地点。\n", id);
            return;
        }
        print_place_detail(p);
        history_stack_push(hs, p->id, p->name);
        favorites_visit(fav, p->name);
    } else if (sub == 3) {
        int lo = 0, hi = 0;
        if (read_int("请输入起始编号：", &lo) != 0 ||
            read_int("请输入结束编号：", &hi) != 0) {
            printf("编号格式无效。\n");
            return;
        }
        const Place *results[32];
        int count = place_hash_range_query(ht, lo, hi, results, 32);
        if (count == 0) {
            printf("范围 [%d, %d] 内没有地点。\n", lo, hi);
            return;
        }
        printf("范围 [%d, %d] 共找到 %d 个地点：\n", lo, hi, count);
        for (int i = 0; i < count; i++) {
            printf("  [%d] %s (%s)\n",
                   results[i]->id, results[i]->name, results[i]->zone);
        }
    } else if (sub == 4) {
        place_hash_print_stats(ht);
    } else {
        printf("无效的子功能选项。\n");
    }
}

static void handle_path_recommend(const PlaceHashTable *ht, const Graph *g,
                                  HistoryStack *hs) {
    printf("\n--- 路径推荐（动态邻接表 + BFS 最短路径）---\n");
    char start_name[INPUT_BUF_LEN];
    char target_name[INPUT_BUF_LEN];
    read_line("请输入起点名称：", start_name, sizeof(start_name));
    read_line("请输入终点名称：", target_name, sizeof(target_name));

    const Place *ps = place_hash_find(ht, start_name);
    const Place *pt = place_hash_find(ht, target_name);
    if (!ps || !pt) {
        printf("起点或终点不存在，请检查地点名称。\n");
        return;
    }

    int max_len = g->num_vertices > 0 ? g->num_vertices : 1;
    int *path = (int *)malloc((size_t)max_len * sizeof(int));
    if (!path) {
        printf("内存分配失败。\n");
        return;
    }
    int dist = -1;
    int ret = graph_bfs_shortest_path(g, ps->id, pt->id, path, max_len, &dist);
    if (ret == 0) {
        printf("推荐最短路径（共经过 %d 段道路）：\n  ", dist);
        for (int i = 0; i <= dist; i++) {
            const Place *node = place_hash_find_by_id(ht, path[i]);
            printf("%s%s", node ? node->name : "未知地点",
                   (i < dist) ? " -> " : "\n");
        }
        history_stack_push(hs, pt->id, pt->name);
    } else if (ret == -1) {
        printf("提示：从“%s”到“%s”当前不可达。\n", ps->name, pt->name);
    } else {
        printf("路径查询失败（错误码 %d）。\n", ret);
    }
    free(path);
}

static void handle_activity_push(const PlaceHashTable *ht, const Graph *g,
                                 ActivityQueue *aq, const HistoryStack *hs) {
    printf("\n--- 活动推送（循环队列）---\n");
    printf("  1. 查看全部活动（按时间顺序）\n");
    printf("  2. 推送附近活动（基于当前位置 BFS 筛选）\n");
    printf("  3. 弹出最早活动（出队）\n");
    printf("  4. 新增活动通知（按时间入队）\n");
    int sub = 0;
    if (read_int("请选择子功能：", &sub) != 0) {
        printf("输入无效。\n");
        return;
    }

    if (sub == 1) {
        activity_queue_print_all(aq);
    } else if (sub == 2) {
        HistoryRecord curr;
        int user_id = 0;
        if (history_stack_top(hs, &curr) == 0) {
            user_id = curr.place_id;
            printf("当前位置：%s (编号 %d)\n", curr.place_name, curr.place_id);
        } else {
            printf("当前无访问历史，默认以正门(编号 0)为参考位置。\n");
        }
        int hops = 2;
        if (read_int("请输入最大可达步数（建议 1-3）：", &hops) != 0 || hops < 0) {
            hops = 2;
        }
        Activity near[ACTIVITY_QUEUE_CAP];
        int n = activity_queue_filter_nearby(aq, g, user_id, hops, near,
                                             ACTIVITY_QUEUE_CAP);
        if (n == 0) {
            printf("附近 %d 步范围内暂无活动。\n", hops);
        } else {
            printf("附近 %d 步范围内共筛选出 %d 条活动：\n", hops, n);
            for (int i = 0; i < n; i++) {
                printf("  [%d] %s | 地点: %s | 时间: %s\n",
                       near[i].id, near[i].title, near[i].location,
                       near[i].time_str);
            }
        }
    } else if (sub == 3) {
        Activity popped;
        if (activity_queue_dequeue(aq, &popped) == 0) {
            printf("已推送并出队最早活动：[%d] %s (%s @ %s)\n",
                   popped.id, popped.title, popped.location, popped.time_str);
        } else {
            printf("活动队列为空，无可出队活动。\n");
        }
    } else if (sub == 4) {
        Activity act;
        memset(&act, 0, sizeof(act));
        if (read_int("请输入活动编号：", &act.id) != 0) {
            printf("活动编号无效。\n");
            return;
        }
        read_line("请输入活动标题：", act.title, sizeof(act.title));
        read_line("请输入活动地点名称：", act.location, sizeof(act.location));
        const Place *p = place_hash_find(ht, act.location);
        if (!p) {
            printf("校园地点“%s”未找到。\n", act.location);
            return;
        }
        act.place_id = p->id;
        read_line("请输入活动时间（如 2026-12-22 14:00）：",
                  act.time_str, sizeof(act.time_str));
        read_line("请输入活动简介：", act.desc, sizeof(act.desc));
        if (activity_queue_enqueue(aq, act) == 0) {
            printf("活动“%s”已按时间顺序入队。\n", act.title);
        } else {
            printf("入队失败：队列已满。\n");
        }
    } else {
        printf("无效的子功能选项。\n");
    }
}

static void handle_history(HistoryStack *hs) {
    printf("\n--- 访问历史（有界栈，容量 %d）---\n", hs->capacity);
    printf("  1. 查看当前位置（top）\n");
    printf("  2. 撤销/返回上一地点（pop）\n");
    printf("  3. 查看全部历史记录\n");
    int sub = 0;
    if (read_int("请选择子功能：", &sub) != 0) {
        printf("输入无效。\n");
        return;
    }

    if (sub == 1) {
        HistoryRecord rec;
        if (history_stack_top(hs, &rec) == 0) {
            printf("当前位置：%s (编号 %d)\n", rec.place_name, rec.place_id);
        } else {
            printf("访问历史为空。\n");
        }
    } else if (sub == 2) {
        HistoryRecord popped;
        if (history_stack_pop(hs, &popped) == 0) {
            printf("已撤销访问：%s (编号 %d)\n",
                   popped.place_name, popped.place_id);
            HistoryRecord now;
            if (history_stack_top(hs, &now) == 0) {
                printf("当前退回至：%s (编号 %d)\n",
                       now.place_name, now.place_id);
            } else {
                printf("已退回起点，历史栈现为空。\n");
            }
        } else {
            printf("访问历史为空，无法撤销。\n");
        }
    } else if (sub == 3) {
        history_stack_print(hs);
    } else {
        printf("无效的子功能选项。\n");
    }
}

static void handle_favorites(const PlaceHashTable *ht, FavoritesList *fav) {
    printf("\n--- 收藏夹（双向链表）---\n");
    printf("  1. 查看收藏夹\n");
    printf("  2. 添加收藏地点\n");
    printf("  3. 删除收藏地点\n");
    printf("  4. 查找收藏并增加使用频率\n");
    printf("  5. 按使用频率降序排序\n");
    int sub = 0;
    if (read_int("请选择子功能：", &sub) != 0) {
        printf("输入无效。\n");
        return;
    }

    if (sub == 1) {
        favorites_print(fav);
    } else if (sub == 2) {
        char name[INPUT_BUF_LEN];
        read_line("请输入要收藏的地点名称：", name, sizeof(name));
        const Place *p = place_hash_find(ht, name);
        if (!p) {
            printf("未找到校园地点“%s”。\n", name);
            return;
        }
        if (favorites_add(fav, p->id, p->name) == 0) {
            printf("已添加/更新收藏：%s\n", p->name);
        }
    } else if (sub == 3) {
        char name[INPUT_BUF_LEN];
        read_line("请输入要删除的收藏地点名称：", name, sizeof(name));
        if (favorites_remove(fav, name) == 0) {
            printf("已删除收藏：%s\n", name);
        } else {
            printf("收藏夹中未找到“%s”。\n", name);
        }
    } else if (sub == 4) {
        char name[INPUT_BUF_LEN];
        read_line("请输入要访问的收藏地点名称：", name, sizeof(name));
        FavoriteNode *node = favorites_find(fav, name);
        if (node) {
            node->freq++;
            printf("找到收藏“%s”（编号 %d），使用频率已更新为 %d 次。\n",
                   node->place_name, node->place_id, node->freq);
        } else {
            printf("收藏夹中未找到“%s”。\n", name);
        }
    } else if (sub == 5) {
        favorites_sort_by_freq(fav);
        printf("已按使用频率降序排序：\n");
        favorites_print(fav);
    } else {
        printf("无效的子功能选项。\n");
    }
}

int main(void) {
    PlaceHashTable *ht = place_hash_create(DEFAULT_HASH_BUCKETS);
    Graph *g = graph_create(12);
    ActivityQueue *aq = activity_queue_create(ACTIVITY_QUEUE_CAP);
    HistoryStack *hs = history_stack_create(MAX_HISTORY_RECORDS);
    FavoritesList *fav = favorites_create();

    if (!ht || !g || !aq || !hs || !fav) {
        fprintf(stderr, "系统初始化失败：内存不足。\n");
        place_hash_free(ht);
        graph_free(g);
        activity_queue_free(aq);
        history_stack_free(hs);
        favorites_free(fav);
        return 1;
    }

    init_campus_data(ht, g, aq, hs, fav);

    int running = 1;
    while (running) {
        printf("\n=== 校园智能导航系统 ===\n");
        printf("1. 地点查询\n");
        printf("2. 路径推荐\n");
        printf("3. 活动推送\n");
        printf("4. 访问历史\n");
        printf("5. 收藏夹\n");
        printf("6. 退出\n");
        int choice = 0;
        if (read_int("请选择：", &choice) != 0) {
            printf("请输入 1~6 之间的数字。\n");
            continue;
        }
        switch (choice) {
            case 1:
                handle_place_query(ht, hs, fav);
                break;
            case 2:
                handle_path_recommend(ht, g, hs);
                break;
            case 3:
                handle_activity_push(ht, g, aq, hs);
                break;
            case 4:
                handle_history(hs);
                break;
            case 5:
                handle_favorites(ht, fav);
                break;
            case 6:
                running = 0;
                printf("感谢使用华东师范大学校园智能导航系统，再见！\n");
                break;
            default:
                printf("无效选项，请输入 1~6。\n");
                break;
        }
    }

    place_hash_free(ht);
    graph_free(g);
    activity_queue_free(aq);
    history_stack_free(hs);
    favorites_free(fav);
    return 0;
}
