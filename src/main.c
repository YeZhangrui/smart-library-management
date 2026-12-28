/*
 * 文件名 ：main.c
 * 功  能 ：程序入口：管理员登录、主菜单循环、启动加载数据、退出保存数据
 * 负责人 ：开发A（组长）
 * 说  明 ：全局数据数组定义在本文件，其它模块通过 common.h 中的 extern 声明访问。
 */
#include "common.h"

/* 管理员账号和密码（课程设计演示用；如要改密码，修改这里即可） */
#define ADMIN_USER "admin"
#define ADMIN_PASS "123456"

/* ================================================================
 * 全局数据定义（与 common.h 里的 extern 声明一一对应）
 * ================================================================ */
Book books[MAX_BOOKS];              /* 全部图书 */
int  bookCount = 0;                 /* 当前图书种数 */

Reader readers[MAX_READERS];        /* 全部读者 */
int    readerCount = 0;             /* 当前读者人数 */

BorrowRecord records[MAX_RECORDS];  /* 全部借阅记录 */
int          recordCount = 0;       /* 当前借阅记录条数 */

/*
 * 函数名：showMainMenu
 * 功  能：在屏幕上打印主菜单（内部函数）。
 * 参  数：无
 * 返回值：无
 */
static void showMainMenu(void)
{
    printf("\n================ 智慧图书管理系统 ================\n");
    printf("  1. 图书管理\n");
    printf("  2. 读者管理\n");
    printf("  3. 借阅管理\n");
    printf("  4. 统计与排行（热门排行 / 统计报表）\n");
    printf("  0. 保存并退出\n");
    printf("==================================================\n");
}

/*
 * 函数名：adminLogin
 * 功  能：管理员登录：最多允许输入 3 次账号和密码（内部函数）。
 * 参  数：无
 * 返回值：登录成功返回 1；3 次都失败返回 0
 * 说  明：密码用明文输入、明文比较，只是课程设计演示写法，不涉及真实安全场景。
 */
static int adminLogin(void)
{
    char user[30];
    char pass[30];
    int attempts = 3;

    printf("********** 欢迎使用智慧图书管理系统 **********\n");
    while (attempts > 0)
    {
        inputLine("管理员账号：", user, sizeof(user));
        inputLine("管理员密码：", pass, sizeof(pass));

        if (strcmp(user, ADMIN_USER) == 0 && strcmp(pass, ADMIN_PASS) == 0)
        {
            printf("登录成功！\n");
            return 1;
        }
        attempts--;
        if (attempts > 0)
        {
            printf("账号或密码错误，还可以再试 %d 次。\n", attempts);
        }
    }
    return 0;
}

/*
 * 函数名：main
 * 功  能：程序主函数，执行流程：
 *         1. 初始化控制台 → 2. 管理员登录 → 3. 加载数据文件
 *         → 4. 循环显示主菜单并调用各模块子菜单 → 5. 退出前保存数据
 * 参  数：无
 * 返回值：0 表示程序正常结束
 */
int main(void)
{
    int choice;

    /* 第 1 步：设置控制台编码为 UTF-8，保证中文正常显示 */
    initConsole();

    /* 第 2 步：管理员登录，失败则直接结束程序 */
    if (!adminLogin())
    {
        printf("登录失败次数过多，程序退出。\n");
        return 0;
    }

    /* 第 3 步：加载上次保存的数据（首次运行没有数据文件，数组保持为空） */
    loadAll();

    /* 第 3.5 步：根据加载到的图书建立 ISBN 索引树（二叉搜索树），加快后续查询 */
    rebuildBookIndex();
    printf("数据加载完成：图书 %d 种，读者 %d 人，借阅记录 %d 条。\n",
           bookCount, readerCount, recordCount);

    /* 第 4 步：主菜单循环，直到用户选择 0 */
    do
    {
        showMainMenu();
        choice = inputInt("请输入功能编号：");

        switch (choice)
        {
            case 1:
                bookMenu();     /* 进入图书管理子菜单，返回后自动回到主菜单 */
                break;
            case 2:
                readerMenu();   /* 进入读者管理子菜单 */
                break;
            case 3:
                borrowMenu();   /* 进入借阅管理子菜单 */
                break;
            case 4:
                statsMenu();    /* 进入统计与排行子菜单 */
                break;
            case 0:
                /* 第 5 步：退出前保存全部数据 */
                if (saveAll())
                {
                    printf("\n数据已保存，感谢使用，再见！\n");
                }
                else
                {
                    printf("\n数据保存失败，请检查程序所在目录是否有写入权限！\n");
                }
                break;
            default:
                printf("无效的功能编号，请重新输入。\n");
                break;
        }
    } while (choice != 0);

    return 0;
}
