# 校园智能导航系统（实验八课程设计）

面向华东师范大学新生的 C 语言（C11）模块化校园智能导航系统。项目综合运用**哈希表、排序数组二分查找、动态邻接表图、广度优先搜索（BFS）、循环队列、有界栈、双向链表**等数据结构，并提供完整的单元测试与 AI 代码审查报告。

## 目录结构

```text
校园导航/
├── .gitignore
├── .gitattributes
├── README.md                          # 仓库总览说明（本文件）
├── campus_nav_project.zip             # 源码压缩备份
└── campus_nav_project/
    └── campus_nav/
        ├── place_hash.h / .c          # 模块 1：地点哈希表（链地址法）+ 排序数组二分查找
        ├── graph.h / .c               # 模块 2：动态邻接表图 + BFS 最短路径
        ├── activity_queue.h / .c      # 模块 3：活动推送循环队列（按时间序 + 附近筛选）
        ├── history_stack.h / .c       # 模块 4：有界访问历史栈（满栈丢弃最早记录）
        ├── favorites_list.h / .c      # 模块 5：收藏夹双向链表（频率计数 + 降序排序）
        ├── campus_nav.c               # 菜单驱动交互式主程序
        ├── test_campus_nav.c          # 全模块自动化单元测试
        ├── Makefile                   # 一键编译、测试与清理
        ├── 项目文档.md                 # 系统架构、数据结构选型与核心算法说明
        ├── AI审查报告.md               # AI 批判时刻：审查发现、修改方案与交互记录
        └── README.md                  # 源码目录说明
```

## 核心功能与数据结构选型

| 功能模块 | 数据结构 | 核心作用 |
| :--- | :--- | :--- |
| 地点查询 | 哈希表（链地址法）+ 排序数组 | 名称 O(1) 平均精确查找（`sum mod 13`）；编号 O(log n) 二分与范围查询 |
| 路径推荐 | 动态邻接表 + 队列 | 稀疏图节省空间，支持 `realloc` 扩容；BFS 计算最短路径并判定不可达 |
| 活动推送 | 循环队列 | FIFO 按时间顺序维护活动通知，结合 BFS 距离筛选附近活动 |
| 访问历史 | 有界顺序栈 | LIFO 支持 `push` / `pop`（撤销）/ `top`，超限自动丢弃最早记录 |
| 收藏夹 | 双向链表 | 动态增删查遍历，维护使用频率并按频率降序排序 |

## 快速开始

进入源码目录后，使用 `make` 编译与运行：

```bash
cd campus_nav_project/campus_nav

# 编译主程序与单元测试
make

# 运行单元测试（覆盖 5 个核心模块）
make test

# 启动交互式校园导航系统
make run

# 清理编译产物
make clean
```

若本机未安装 `make`，可直接使用 `gcc` 编译：

```bash
cd campus_nav_project/campus_nav
gcc -Wall -Wextra -std=c11 -O2 -o campus_nav campus_nav.c place_hash.c graph.c activity_queue.c history_stack.c favorites_list.c
gcc -Wall -Wextra -std=c11 -O2 -o test_campus_nav test_campus_nav.c place_hash.c graph.c activity_queue.c history_stack.c favorites_list.c
./test_campus_nav
./campus_nav
```

## 相关文档

- **项目设计文档**：[`campus_nav_project/campus_nav/项目文档.md`](campus_nav_project/campus_nav/项目文档.md)（系统架构、选型理由与算法说明）
- **AI 批判审查报告**：[`campus_nav_project/campus_nav/AI审查报告.md`](campus_nav_project/campus_nav/AI审查报告.md)（含模块化、动态扩容、BFS 不可达、哈希释放及循环队列回绕修正记录）
