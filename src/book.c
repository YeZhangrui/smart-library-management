/*
 * 文件名 ：book.c
 * 功  能 ：图书管理模块：图书的添加、删除、按 ISBN 查询、显示全部
 * 负责人 ：开发A（组长）
 * 包含函数：bookMenu / printBook / findBookByIsbn / addBook / deleteBook / listAllBooks
 * 完成标准：子菜单每一项都能正确运行；对非法输入（空 ISBN、重复 ISBN、馆藏数为负等）
 *           给出清楚的提示，程序不崩溃、数组不越界。
 * 状  态 ：开发A 已实现全部 5 个业务函数（2026-12-28）
 */
#include "common.h"

/* ================================================================
 * 函数名：bookMenu
 * 功  能 ：图书管理子菜单：循环显示菜单项，根据用户输入调用对应功能函数，
 *          选择 0 时返回主菜单。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A（菜单已写好，一般不需要改动）
 * 说  明 ：每执行完一个功能都用 pauseScreen() 暂停一下，方便看清结果。
 * ================================================================ */
void bookMenu(void)
{
    int choice;

    do
    {
        printf("\n-------------- 图书管理 --------------\n");
        printf("  1. 添加图书\n");
        printf("  2. 删除图书\n");
        printf("  3. 按 ISBN 查询图书\n");
        printf("  4. 显示全部图书\n");
        printf("  0. 返回主菜单\n");
        printf("--------------------------------------\n");

        choice = inputInt("请选择功能编号：");

        switch (choice)
        {
            case 1:
                addBook();
                break;
            case 2:
                deleteBook();
                break;
            case 3:
            {
                /* 花括号不能省：在 case 里定义变量需要用它限定作用域 */
                char isbn[20];
                int idx;

                inputLine("请输入要查询的 ISBN：", isbn, sizeof(isbn));
                idx = findBookByIsbn(isbn);
                if (idx >= 0)
                {
                    printBook(&books[idx]);
                }
                else
                {
                    printf("未找到 ISBN 为 %s 的图书。\n", isbn);
                }
                break;
            }
            case 4:
                listAllBooks();
                break;
            case 0:
                break;              /* 返回主菜单 */
            default:
                printf("输入有误，请重新选择！\n");
                break;
        }

        if (choice != 0)
        {
            pauseScreen();
        }
    } while (choice != 0);
}

/*
 * 函数名：printBook
 * 功  能 ：按统一格式打印一本图书的信息（一行显示，便于列表和查询结果复用）。
 * 参  数 ：b —— 指向要打印的图书（例如 &books[0]）
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：直接用 printf 按固定顺序输出 ISBN、书名、作者、分类、馆藏、可借、累计借阅次数。
 *          全模块只在这里定义输出格式，保证显示风格统一。
 */
void printBook(const Book *b)
{
    printf("ISBN %s | 《%s》 | 作者 %s | 分类 %s | 馆藏 %d 本 | 可借 %d 本 | 累计借阅 %d 次\n",
           b->isbn, b->title, b->author, b->category, b->total, b->available, b->borrowCount);
}

/*
 * 函数名：findBookByIsbn
 * 功  能 ：按 ISBN 精确查找图书。
 * 参  数 ：isbn —— 要查找的 ISBN 字符串
 * 返回值 ：找到返回该图书在 books 数组中的下标（0 ~ bookCount-1）；找不到返回 -1
 * 负责人 ：开发A
 * 思  路 ：从第 0 本到第 bookCount-1 本依次用 strcmp 比较 ISBN，
 *          相同就返回下标；循环结束还没找到说明不存在，返回 -1。
 * 说  明 ：借阅模块、统计与排行模块也会调用本函数，返回值约定不能改。
 */
int findBookByIsbn(const char *isbn)
{
    int i;

    for (i = 0; i < bookCount; i++)
    {
        if (strcmp(books[i].isbn, isbn) == 0)
        {
            return i;
        }
    }
    return -1;
}

/*
 * 函数名：addBook
 * 功  能 ：录入一本新图书：从键盘输入 ISBN、书名、作者、分类、馆藏册数，
 *          保存到 books 数组末尾；新书可借数量 = 馆藏册数，借阅次数 = 0。
 * 参  数 ：无（信息在函数内从键盘输入）
 * 返回值 ：1 添加成功；0 添加失败（书库已满 / ISBN 为空或重复 / 书名为空 / 馆藏册数不合法）
 * 负责人 ：开发A
 * 思  路 ：① 先检查书库是否已满；② 读入 ISBN，检查不能为空、不能和已有图书重复；
 *          ③ 读入书名（不能为空）、作者、分类；④ 读入馆藏册数，必须大于 0；
 *          ⑤ 全部通过才把数据写入 books[bookCount]，最后 bookCount++。
 * 说  明 ：ISBN、书名等先用局部数组接收，校验通过后再拷贝进结构体，
 *          这样校验失败时不会在数组里留下“半本书”。
 */
int addBook(void)
{
    char isbn[20];
    char title[60];
    char author[40];
    char category[20];
    int total;
    Book *b;                    /* 指向新图书在数组中的位置 */

    if (bookCount >= MAX_BOOKS)
    {
        printf("书库已满（最多 %d 种），添加失败。\n", MAX_BOOKS);
        return 0;
    }

    inputLine("请输入 ISBN：", isbn, sizeof(isbn));
    if (strlen(isbn) == 0)
    {
        printf("ISBN 不能为空，添加失败。\n");
        return 0;
    }
    if (findBookByIsbn(isbn) != -1)
    {
        printf("ISBN %s 已存在，不能重复添加。\n", isbn);
        return 0;
    }

    inputLine("请输入书名：", title, sizeof(title));
    if (strlen(title) == 0)
    {
        printf("书名不能为空，添加失败。\n");
        return 0;
    }
    inputLine("请输入作者：", author, sizeof(author));
    inputLine("请输入分类（例如：计算机）：", category, sizeof(category));

    total = inputInt("请输入馆藏册数：");
    if (total <= 0)
    {
        printf("馆藏册数必须大于 0，添加失败。\n");
        return 0;
    }

    /* 校验全部通过：把数据存入数组末尾（两个数组长度相同，strcpy 不会越界） */
    b = &books[bookCount];
    strcpy(b->isbn, isbn);
    strcpy(b->title, title);
    strcpy(b->author, author);
    strcpy(b->category, category);
    b->total = total;
    b->available = total;       /* 新书全部在馆可借 */
    b->borrowCount = 0;         /* 还没被借过 */
    bookCount++;

    printf("添加成功：《%s》（ISBN %s），馆藏 %d 本。\n", b->title, b->isbn, b->total);
    return 1;
}

/*
 * 函数名：deleteBook
 * 功  能 ：按 ISBN 删除一本图书。
 * 参  数 ：无（ISBN 在函数内从键盘输入）
 * 返回值 ：1 删除成功；0 删除失败（ISBN 为空 / 图书不存在 / 该书还有书在外未还）
 * 负责人 ：开发A
 * 思  路 ：① 读入 ISBN 并查找；② 如果 available < total，说明还有书被借出未还，
 *          不允许删除（历史借阅记录继续保留）；③ 否则把下标 idx 之后的图书依次
 *          往前挪一位，再把 bookCount 减 1，数组就保持连续。
 */
int deleteBook(void)
{
    char isbn[20];
    int idx;
    int i;

    inputLine("请输入要删除的图书 ISBN：", isbn, sizeof(isbn));
    if (strlen(isbn) == 0)
    {
        printf("ISBN 不能为空，删除失败。\n");
        return 0;
    }

    idx = findBookByIsbn(isbn);
    if (idx == -1)
    {
        printf("未找到 ISBN 为 %s 的图书，删除失败。\n", isbn);
        return 0;
    }
    if (books[idx].available < books[idx].total)
    {
        printf("《%s》还有 %d 本被借出未还，不能删除。\n",
               books[idx].title, books[idx].total - books[idx].available);
        return 0;
    }

    printf("已删除图书《%s》（ISBN %s）。\n", books[idx].title, isbn);

    /* 后面的图书依次前移，填补被删除的位置 */
    for (i = idx; i < bookCount - 1; i++)
    {
        books[i] = books[i + 1];
    }
    bookCount--;
    return 1;
}

/*
 * 函数名：listAllBooks
 * 功  能 ：显示书库中的全部图书（没有图书时提示“书库为空”）。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：先判断 bookCount 是否为 0；不为 0 时打印表头，再循环调用 printBook
 *          逐本输出，最后打印总种数。
 */
void listAllBooks(void)
{
    int i;

    if (bookCount == 0)
    {
        printf("当前书库为空。\n");
        return;
    }

    printf("================ 全部图书（共 %d 种） ================\n", bookCount);
    for (i = 0; i < bookCount; i++)
    {
        printf("[%d] ", i + 1);
        printBook(&books[i]);
    }
    printf("======================================================\n");
}
