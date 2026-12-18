#ifndef GRAPH_H
#define GRAPH_H

/* 邻接表边节点 */
typedef struct AdjNode {
    int dest;
    struct AdjNode *next;
} AdjNode;

/* 动态邻接表图（无向图，支持动态扩容以应对新增地点） */
typedef struct {
    AdjNode **adj_lists;
    int num_vertices;
    int capacity;
    int num_edges;
} Graph;

/* 创建动态邻接表图，initial_vertices 为初始顶点数 */
Graph *graph_create(int initial_vertices);

/* 动态扩展顶点数至至少 vertex_count，成功返回 0，失败返回 -1 */
int graph_ensure_vertices(Graph *g, int vertex_count);

/* 添加无向道路边 (u, v)，自动去重，成功返回 0，失败返回 -1 */
int graph_add_edge(Graph *g, int u, int v);

/*
 * BFS 最短路径算法：
 *   start, target: 起点和终点编号
 *   path_out: 输出路径数组（包含起点和终点）
 *   max_path_len: path_out 数组最大容量
 *   dist_out: 输出最短路径长度（边数）；不可达时置为 -1
 * 返回值：
 *   0  - 成功找到最短路径
 *  -1  - 起点与终点不可达
 *  -2  - 参数非法、输出缓冲不足或内存分配失败
 */
int graph_bfs_shortest_path(const Graph *g, int start, int target,
                            int *path_out, int max_path_len, int *dist_out);

/* 计算从 start 出发到所有顶点的最短边数，不可达顶点距离为 -1 */
int graph_bfs_distances(const Graph *g, int start, int *dist_out, int max_nodes);

/* 释放图及所有邻接表节点内存 */
void graph_free(Graph *g);

#endif /* GRAPH_H */
