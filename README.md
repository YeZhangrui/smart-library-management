# 智慧图书管理系统（大一 C 语言课程设计 · 两人开发简化版）

> 当前阶段：**图书、借阅、读者三个模块的业务函数已全部实现并通过测试**（开发A 的 `book.c` / `borrow.c`，含 ISBN 二叉搜索树索引；开发B 的 `reader.c`）；**只剩 `stats.c` 的 2 个业务函数**（`showHotRanking`、`exportReport`）是带实现提示的 TODO。

## 1. 快速开始

环境：MinGW gcc（已在本机 gcc 16.1 验证）或 Dev-C++。

```powershell
cd src
gcc -Wall -Wextra -std=c99 main.c util.c file.c book.c reader.c borrow.c stats.c -o lms.exe
.\lms.exe
```

- Dev-C++：文件 → 新建 → 项目 → Console Application，把 `src` 下 7 个 `.c` 文件和 `common.h` 加入项目，编译运行。
- 管理员账号：`admin`，密码：`123456`（在 `main.c` 顶部的宏里修改）。
- 首次运行当前目录没有数据文件，按空数据处理；主菜单选 `0` 退出时会生成 `books.dat`、`readers.dat`、`records.dat`（空数据）。
- 目前只有“统计与排行”里的两个功能会打印 `[待实现] ...`，其余模块均可正常使用。
- OJ 题库可用 `python oj/verify.py` 一键复验（需要 Python 3 和 gcc；6 题共 42 组测试）。

## 2. 功能范围（两人简化版）

| 模块 | 包含功能 |
|---|---|
| 图书管理 | 添加图书、删除图书、按 ISBN 查询、显示全部图书 |
| 读者管理 | 注册读者（证号从 1001 自动递增）、按证号查询、显示全部读者 |
| 借阅管理 | 借书、还书（自动算逾期罚金）、显示全部借阅记录 |
| 统计与排行 | 热门图书排行榜（Top-K）、导出统计报表 `report.txt`（馆藏借阅汇总 + 热门前 10 + 逾期未还清单） |
| 支撑功能 | 管理员登录、数据自动加载/保存、输入校验工具、日期计算工具 |

为符合两人开发的投入，以下完整版功能已**删去**（如提前完成可作为扩展加回，见《项目大纲.md》末尾）：修改图书、关键字搜索、按分类浏览；读者注销、修改、按姓名查找；续借、按读者查询借阅记录、单独逾期清单菜单；智能图书推荐、按分类统计。

## 3. 目录结构

```
LMS/
├── README.md              本文件：编译运行、协作约定
├── 项目大纲.md            分工、数据结构、接口、测试、进度、评分对照（两人简化版）
├── src/
│   ├── common.h           公共头文件：常量、结构体、全局数据、全部函数声明（开发A 维护）
│   ├── main.c             程序入口：全局数据定义、管理员登录、主菜单（开发A）
│   ├── util.c             输入工具、暂停、日期工具（开发A，已完成）
│   ├── file.c             数据文件加载 loadAll / 保存 saveAll（开发A，已完成）
│   ├── book.c             图书管理模块（开发A）
│   ├── reader.c           读者管理模块（开发B）
│   ├── borrow.c           借阅管理模块（开发A）
│   └── stats.c            统计与排行模块：排行榜 / 报表（开发B）
└── oj/
    ├── P1_借阅排行榜/        每题目录内含：题面.md、solution.c、算法分析与测试说明.md、testdata/
    ├── P2_逾期罚金/          （testdata：sample、test01~test06、in.txt / out.txt）
    ├── P3_ISBN校验/
    ├── P4_到期提醒/
    ├── P5_借阅高峰/
    ├── P6_ISBN索引树/        （二叉搜索树）
    ├── verify.py             一键复验：编译 6 份参考代码并逐组比对输出
    ├── 提交说明与题目清单.md  6 道题一览、测试组数、复杂度
    └── 验收记录.md           42 组测试的本地验收结果
```

运行后在“当前工作目录”生成：`books.dat`、`readers.dat`、`records.dat`（二进制数据），导出报表时生成 `report.txt`（文本）。

## 4. 文件与负责人

| 文件 | 内容 | 状态 | 负责人 |
|---|---|---|---|
| `src/common.h` | 常量、结构体、全局声明、函数声明 | 已完成 | 开发A（组长） |
| `src/main.c` | 登录、主菜单、启动加载/退出保存 | 已完成 | 开发A（组长） |
| `src/util.c` | `initConsole` `inputLine` `inputInt` `pauseScreen` `getToday` `daysBetween` `addDays` | 已完成 | 开发A（组长） |
| `src/file.c` | `loadAll` `saveAll` 及 6 个内部读写函数 | 已完成 | 开发A（组长） |
| `src/book.c` | `printBook` `findBookByIsbn` `addBook` `deleteBook` `listAllBooks` `rebuildBookIndex` `showBookIndex` + `bookMenu`（含 ISBN 二叉搜索树索引） | **已实现**（7 个） | 开发A（组长） |
| `src/reader.c` | `printReader` `findReaderById` `addReader` `listAllReaders` + `readerMenu` | **已实现**（4 个） | 开发B |
| `src/borrow.c` | `printRecord` `calcFine` `borrowBook` `returnBook` `listAllRecords` + `borrowMenu` | **已实现**（5 个） | 开发A（组长） |
| `src/stats.c` | `showHotRanking` `exportReport` + `statsMenu` | 待实现（2 个） | 开发B |
| `oj/` | 6 道 OJ 题的题面、参考代码、算法分析、测试数据 | 已验收：42 组测试全部通过（`python oj/verify.py` 可复验） | 测试人员 |

统计：`common.h` 共声明 **31 个函数**（4 个子菜单 + 9 个工具/文件函数 + 18 个业务函数），目前已完成 29 个，**还剩 `stats.c` 的 2 个业务函数待实现**。

## 5. 待实现清单与建议顺序

**已完成（2026-12-28）**
- 开发A：`book.c`（`printBook` `findBookByIsbn` `addBook` `deleteBook` `listAllBooks`，以及索引树 `rebuildBookIndex` `showBookIndex`）、`borrow.c`（`printRecord` `calcFine` `borrowBook` `returnBook` `listAllRecords`）
- 开发B：`reader.c`（`printReader` `findReaderById` `addReader` `listAllReaders`）

**待实现（开发B，`stats.c`，2 个）**
- `showHotRanking`(中)：热门图书排行榜 Top-K
- `exportReport`(中)：导出统计报表 `report.txt`

每个待实现函数上方都写好了：功能、参数、返回值、负责人、**实现步骤提示（TODO）**。照着提示写，写完把 `[待实现]` 那行和 `(void)参数;` 删掉。

> 提醒：报表模块 `exportReport` 会调用 `findBookByIsbn`、`calcFine`，这两个函数都已实现，可以直接联调；`showHotRanking` 只依赖 `books` 数组和排序。

## 6. 编码约定（重要）

1. **只改自己负责的 `.c` 文件**；`common.h`、`main.c`、`util.c`、`file.c` 由开发A 统一修改，结构体字段和已有函数声明不要擅自改。
2. 函数名、参数、返回值必须和 `common.h` 保持一致；需要辅助函数请用 `static` 写在自己的 `.c` 里，不要改公共头文件。
3. 变量定义放在函数或代码块的开头，不使用 C99 之外的新特性（兼容 Dev-C++ 默认设置）。
4. 输入统一用 `inputLine` / `inputInt`，**不要用 `scanf("%s")` 或 `gets`**（易溢出、残留回车）。
5. 字符串比较用 `strcmp`，判断包含用 `strstr`，取长度用 `strlen`；往结构体字符数组里写内容时，直接把该数组和 `sizeof(数组)` 传给 `inputLine`，天然不会越界。
6. 删除数组元素用“后面元素依次前移 + 计数减 1”；数组下标访问前一定先检查 `idx >= 0`、`i < 数量`。
7. 每个函数保留顶部注释并写清思路，关键步骤加行内注释；完成后删除 `[待实现]` 提示。
8. 源码保存为 **UTF-8** 编码；程序运行时 `initConsole()` 会把控制台切到 UTF-8，不需要自己再处理乱码。
9. 交代码前自己先编译：要求 **0 error，尽量 0 warning**（`-Wall -Wextra`），然后把自己的 `.c` 文件交给对方集成，并说明改了哪些函数、怎么自测的。
10. 数据文件（`.dat`）和编译产物（`.exe`）不要提交到仓库；需要演示数据时单独准备一份。

## 7. 常见问题

- **运行后选择功能只显示 `[待实现]`？** 目前只有“统计与排行”里的 `showHotRanking`、`exportReport` 还没实现，其余功能都能正常使用。
- **改了 `common.h` 里的宏（如 `BORROW_DAYS`）要重新编译吗？** 要，改完所有 `.c` 都要重新编译。
- **想清空所有数据重新测试？** 关闭程序后删除 `books.dat`、`readers.dat`、`records.dat` 三个文件即可。
- **日期怎么表示？** 统一是 8 位整数 `yyyymmdd`，例如 2026 年 12 月 28 日写成 `20261228`，`0` 表示未归还。
- **怎么测试逾期罚金？** 见《项目大纲.md》第十四节的测试技巧。

更多设计细节、业务规则、测试用例和 5 天进度安排见 [项目大纲.md](项目大纲.md)。
