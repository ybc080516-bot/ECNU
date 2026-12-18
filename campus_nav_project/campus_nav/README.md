# 实验八：校园智能导航系统（C 语言实现）

本工程根据《Project指南》设计并实现，综合运用 **哈希表（链地址法）+ 排序数组二分查找**、**动态邻接表图 + BFS 最短路径**、**循环队列**、**有界栈** 和 **双向链表**，面向华东师范大学新生提供校园智能导航功能。

## 文件结构

- `place_hash.h` / `place_hash.c`：地点哈希表（除留余数法 `m=13`、链地址法）及按编号排序数组二分查找/范围查询
- `graph.h` / `graph.c`：动态邻接表图（支持 `realloc` 动态扩容）与 BFS 最短路径算法（含不可达判定）
- `activity_queue.h` / `activity_queue.c`：活动推送循环队列（按时间顺序入队/出队，结合图 BFS 筛选附近活动）
- `history_stack.h` / `history_stack.c`：有界访问历史栈（支持 `push`/`pop`/`top`，超出上限自动丢弃最早记录）
- `favorites_list.h` / `favorites_list.c`：收藏夹双向链表（支持增删查遍历、使用频率计数与降序排序）
- `campus_nav.c`：菜单驱动交互式主程序
- `test_campus_nav.c`：覆盖 5 个核心模块共 10 个测试用例的自动化测试程序
- `Makefile`：一键编译与运行测试脚本

## 编译与运行

```bash
# 编译主程序与测试程序
make

# 运行单元测试
make test

# 运行交互式导航系统
make run

# 清理编译产物
make clean
```

若环境无 `make`，可直接使用 `gcc` 编译：

```bash
gcc -Wall -Wextra -std=c11 -O2 -o campus_nav campus_nav.c place_hash.c graph.c activity_queue.c history_stack.c favorites_list.c
gcc -Wall -Wextra -std=c11 -O2 -o test_campus_nav test_campus_nav.c place_hash.c graph.c activity_queue.c history_stack.c favorites_list.c
./test_campus_nav
```

## 项目文档与审查材料

- `项目文档.md`：系统架构、数据结构选型、算法说明、测试与分工。
- `AI审查报告.md`：AI 模块审查发现、修改方案、交互记录和常见问题总结。
