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
