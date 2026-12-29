/*
 * 文件名 ：common.h
 * 功  能 ：智慧图书管理系统 —— 公共头文件（两人开发简化版）
 * 作  用 ：集中定义系统常量、数据结构、全局数据和各模块函数声明；
 *          所有 .c 文件都要 #include "common.h"。
 * 负责人 ：开发A（组长）
 * 注  意 ：各成员只实现自己负责的 .c 文件里的函数，
 *          不要擅自修改本文件中的结构体和已有函数声明；
 *          确有需要，先和组长商量后再统一修改。
 * 日  期 ：2026-12-28
 */

#ifndef LMS_COMMON_H
#define LMS_COMMON_H

#include <stdio.h>    /* printf / scanf / FILE / fopen / fread / fwrite 等 */
#include <stdlib.h>   /* system 等 */
#include <string.h>   /* strcmp / strcspn / strchr / strstr 等 */
#include <time.h>     /* time / localtime，用于获取系统当前日期 */

/* ================================================================
 * 一、系统常量（统一在头文件里定义，避免各模块写死数字）
 * ================================================================ */
#define MAX_BOOKS        1000   /* 书库最多能存放的图书种类数 */
#define MAX_READERS      500    /* 最多注册的读者人数 */
#define MAX_RECORDS      5000   /* 最多保存的借阅记录条数 */
#define MAX_BORROW       5      /* 每位读者最多同时借阅的图书数量 */
#define BORROW_DAYS      30     /* 借书的借期（天） */
#define REMIND_DAYS      3      /* 临期提醒天数：应还日期在未来 3 天内即纳入预警 */
#define FINE_PER_DAY     0.20   /* 逾期罚金：每逾期 1 天应收 0.20 元 */

/* 控制台文字颜色编号（供 setTextColor 使用） */
#define COLOR_DEFAULT    0      /* 默认颜色 */
#define COLOR_GREEN      1      /* 绿色：操作成功、状态正常 */
#define COLOR_YELLOW     2      /* 黄色：临期提醒、警告 */
#define COLOR_RED        3      /* 红色：逾期、错误、失败 */
#define COLOR_CYAN       4      /* 青色：标题栏、菜单边框 */

/* 数据文件名（保存在程序运行时的当前目录） */
#define BOOK_FILE        "books.dat"    /* 图书数据（二进制文件） */
#define READER_FILE      "readers.dat"  /* 读者数据（二进制文件） */
#define RECORD_FILE      "records.dat"  /* 借阅记录数据（二进制文件） */
#define REPORT_FILE      "report.txt"   /* 导出的统计报表（文本，可直接用记事本打开） */

/* ================================================================
 * 二、数据结构
 * ================================================================ */

/*
 * 图书信息
 * 字段说明：
 *   isbn        —— 国际标准书号，作为图书的唯一标识（主键），不允许重复
 *   title       —— 书名
 *   author      —— 作者
 *   category    —— 图书分类，例如：计算机、文学、历史、数学
 *   total       —— 馆藏总册数（>= 0）
 *   available   —— 当前在馆可借册数（0 <= available <= total）
 *                  借出一本 available--，归还一本 available++
 *   borrowCount —— 被借阅过的累计次数，用于热门排行榜
 */
typedef struct
{
    char isbn[20];
    char title[60];
    char author[40];
    char category[20];
    int  total;
    int  available;
    int  borrowCount;
} Book;

/*
 * 读者信息
 * 字段说明：
 *   id          —— 读者证号，唯一，从 1001 开始依次递增
 *   name        —— 读者姓名
 *   phone       —— 联系电话（11 位手机号）
 *   borrowedNow —— 该读者当前尚未归还的图书数量（不能超过 MAX_BORROW）
 */
typedef struct
{
    int  id;
    char name[30];
    char phone[15];
    int  borrowedNow;
} Reader;

/*
 * 借阅记录
 * 字段说明：
 *   recordId   —— 借阅记录编号，从 1 开始递增（记录不做物理删除）
 *   readerId   —— 借书人的读者证号
 *   isbn       —— 所借图书的 ISBN
 *   borrowDate —— 借出日期，格式 yyyymmdd，例如 20261228
 *   dueDate    —— 应还日期，格式 yyyymmdd（借出日期 + BORROW_DAYS 天）
 *   returnDate —— 实际归还日期，格式 yyyymmdd；0 表示尚未归还
 *   fine       —— 归还时产生的逾期罚金（元），未逾期为 0
 */
typedef struct
{
    int    recordId;
    int    readerId;
    char   isbn[20];
    int    borrowDate;
    int    dueDate;
    int    returnDate;
    double fine;
} BorrowRecord;

/* ================================================================
 * 三、全局数据（真正的定义写在 main.c 中，这里只是声明，供各模块共用）
 * ================================================================ */
extern Book books[MAX_BOOKS];          /* 全部图书 */
extern int  bookCount;                 /* 当前图书种数 */

extern Reader readers[MAX_READERS];    /* 全部读者 */
extern int    readerCount;             /* 当前读者人数 */

extern BorrowRecord records[MAX_RECORDS];  /* 全部借阅记录 */
extern int          recordCount;           /* 当前借阅记录条数 */

/* ================================================================
 * 四、通用工具模块（util.c，开发A 已实现，直接调用）
 * ================================================================ */

/* 把 Windows 控制台设为 UTF-8 编码，防止中文乱码；程序启动时调用一次 */
void initConsole(void);

/* 设置控制台文字颜色（参数取 COLOR_DEFAULT / COLOR_GREEN / COLOR_YELLOW / COLOR_RED / COLOR_CYAN） */
void setTextColor(int color);

/* 恢复控制台默认文字颜色 */
void resetTextColor(void);

/* 输出提示语并从键盘读入一行字符串（可含空格），自动去掉行尾回车 */
void inputLine(const char *prompt, char *buf, int size);

/* 输出提示语并读入密码（交互终端下以 * 号掩码显示，支持退格；非交互重定向时自动退回行读取） */
void inputPassword(const char *prompt, char *buf, int size);

/* 输出提示语并读入一个整数；输入不合法时会提示重新输入 */
int inputInt(const char *prompt);

/* 暂停程序，先输出“按回车键继续...”，等用户按下回车再继续 */
void pauseScreen(void);

/* 返回系统当前日期，格式 yyyymmdd，例如 20261228 */
int getToday(void);

/* 计算两个日期相差的天数：返回值 = date2 - date1（date2 晚于 date1 时为正数） */
int daysBetween(int date1, int date2);

/* 返回日期 date 往后推 days 天后的新日期（要求 days >= 0） */
int addDays(int date, int days);

/* ================================================================
 * 五、文件模块（file.c，开发A 已实现，直接调用）
 * ================================================================ */

/* 程序启动时调用：加载 3 个数据文件；返回成功读取的文件个数（0~3），文件不存在视为空数据 */
int loadAll(void);

/* 程序退出前调用：把全部数据保存到 3 个数据文件；全部成功返回 1，否则返回 0 */
int saveAll(void);

/* ================================================================
 * 六、图书管理模块（book.c，负责人：开发A）
 * ================================================================ */

/* 图书管理子菜单：循环显示菜单，直到用户选择 0 返回主菜单 */
void bookMenu(void);

/* 按统一格式打印一本图书的信息 */
void printBook(const Book *b);

/* 按 ISBN 查找图书：找到返回它在 books 数组中的下标，找不到返回 -1 */
int findBookByIsbn(const char *isbn);

/* 添加图书（ISBN 不能重复）；成功返回 1，失败返回 0 */
int addBook(void);

/* 删除图书（有书在外未还时不允许删除）；成功返回 1，失败返回 0 */
int deleteBook(void);

/* 按表格形式显示全部图书 */
void listAllBooks(void);

/* ================================================================
 * 七、读者管理模块（reader.c，负责人：开发B）
 * ================================================================ */

/* 读者管理子菜单：循环显示菜单，直到用户选择 0 返回主菜单 */
void readerMenu(void);

/* 按统一格式打印一位读者的信息 */
void printReader(const Reader *r);

/* 按读者证号查找读者：找到返回它在 readers 数组中的下标，找不到返回 -1 */
int findReaderById(int id);

/* 注册新读者（证号自动生成）；成功返回 1，失败返回 0 */
int addReader(void);

/* 按表格形式显示全部读者 */
void listAllReaders(void);

/* ================================================================
 * 八、借阅管理模块（borrow.c，负责人：开发A）
 * ================================================================ */

/* 借阅管理子菜单：循环显示菜单，直到用户选择 0 返回主菜单 */
void borrowMenu(void);

/* 按统一格式打印一条借阅记录 */
void printRecord(const BorrowRecord *r);

/* 计算逾期罚金：returnDate 晚于 dueDate 的天数 × FINE_PER_DAY，未逾期返回 0 */
double calcFine(int dueDate, int returnDate);

/* 借书：输入读者证号和 ISBN，校验通过后新增借阅记录并更新库存；成功返回 1，失败返回 0 */
int borrowBook(void);

/* 还书：输入读者证号和 ISBN，找到未归还记录，计算罚金并恢复库存；成功返回 1，失败返回 0 */
int returnBook(void);

/* 显示全部借阅记录 */
void listAllRecords(void);

/* 开机主动预警看板：加载数据后自动统计并提示已逾期、今天到期和临期未还条数 */
void showDueSummary(void);

/* 临期与逾期催还清单：按应还日期升序、读者证号升序、书名字典序升序输出，并附读者电话 */
void listDueAlerts(void);

/* ================================================================
 * 九、统计与排行模块（stats.c，负责人：开发B）
 * ================================================================ */

/* 统计与排行子菜单：循环显示菜单，直到用户选择 0 返回主菜单 */
void statsMenu(void);

/* 热门图书排行榜：输入榜单长度 k，按借阅次数降序显示前 k 名（次数相同按 ISBN 升序） */
void showHotRanking(void);

/* 导出统计报表到 report.txt（统计汇总 + 热门前 10 + 逾期未还清单）；成功返回 1，失败返回 0 */
int exportReport(void);

#endif /* LMS_COMMON_H */
