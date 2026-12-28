/*
 * 文件名 ：book.c
 * 功  能 ：图书管理模块：图书的添加、删除、按 ISBN 查询、显示全部
 * 负责人 ：开发A（组长）
 * 包含函数：bookMenu / printBook / findBookByIsbn / addBook / deleteBook / listAllBooks
 * 完成标准：子菜单每一项都能正确运行；对非法输入（空 ISBN、重复 ISBN、馆藏数为负等）
 *           给出清楚的提示，程序不崩溃、数组不越界。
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
 * 功  能 ：按统一格式打印一本图书的信息。
 * 参  数 ：b —— 指向要打印的图书（例如 &books[0]）
 * 返回值 ：无
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   用 printf 输出：ISBN、书名、作者、分类、馆藏总数、可借数量、累计借阅次数。
 *   建议写成两行，例如：
 *   ISBN：9787115428028 | 书名：C程序设计 | 作者：谭浩强 | 分类：计算机
 *   馆藏：5 本，可借：3 本，累计借阅：12 次
 *   注意：按 ISBN 查询、显示全部图书都会调用本函数，
 *         所以输出格式只在这里定义一次，保证全模块风格统一。
 */
void printBook(const Book *b)
{
    /* TODO：开发A 在此编写打印一本图书的代码 */
    (void)b;   /* 暂时没用到参数，避免编译器警告；实现后请删掉这一行 */
    printf("  [待实现] 打印图书信息 —— 负责人：开发A（book.c）\n");
}

/*
 * 函数名：findBookByIsbn
 * 功  能 ：按 ISBN 精确查找图书。
 * 参  数 ：isbn —— 要查找的 ISBN 字符串
 * 返回值 ：找到返回该图书在 books 数组中的下标（0 ~ bookCount-1）；找不到返回 -1
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 用 for 循环遍历 i = 0 到 bookCount - 1；
 *   2. 用 strcmp(books[i].isbn, isbn) == 0 判断是否相同；
 *   3. 找到就 return i；循环结束还没找到就 return -1。
 * 说  明 ：借阅模块、统计与排行模块也会调用本函数，返回值约定不能改。
 */
int findBookByIsbn(const char *isbn)
{
    /* TODO：开发A 在此编写按 ISBN 查找的代码 */
    (void)isbn;
    printf("  [待实现] 按 ISBN 查找图书 —— 负责人：开发A（book.c）\n");
    return -1;
}

/*
 * 函数名：addBook
 * 功  能 ：录入一本新图书：从键盘输入 ISBN、书名、作者、分类、馆藏册数，
 *          保存到 books 数组末尾；新书可借数量 = 馆藏册数，借阅次数 = 0。
 * 参  数 ：无（信息在函数内从键盘输入）
 * 返回值 ：1 添加成功；0 添加失败（书库已满 / ISBN 重复 / 输入信息不合法）
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 先判断 bookCount >= MAX_BOOKS，满了就提示“书库已满”并返回 0；
 *   2. 用 inputLine 依次读入：ISBN、书名、作者、分类；
 *      用 inputInt 读入馆藏册数 total；
 *   3. 校验：
 *        - ISBN、书名不能是空字符串（strlen(...) == 0 视为空）；
 *        - total 必须大于 0（total <= 0 提示并返回 0）；
 *        - 调用 findBookByIsbn 检查 ISBN 是否已存在，存在则提示重复并返回 0；
 *   4. 把信息存入 books[bookCount]：
 *        available = total;  borrowCount = 0;
 *      （直接把 inputLine 读进结构体的字符数组字段，长度就是数组大小，不会越界）
 *   5. bookCount++；打印“添加成功”；返回 1。
 */
int addBook(void)
{
    /* TODO：开发A 在此编写添加图书的代码 */
    printf("  [待实现] 添加图书 —— 负责人：开发A（book.c）\n");
    return 0;
}

/*
 * 函数名：deleteBook
 * 功  能 ：按 ISBN 删除一本图书。
 * 参  数 ：无（ISBN 在函数内从键盘输入）
 * 返回值 ：1 删除成功；0 删除失败（ISBN 为空 / 图书不存在 / 该书还有书在外未还）
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 输入要删除的 ISBN，用 findBookByIsbn 得到下标 idx，idx == -1 提示不存在；
 *   2. 检查 books[idx].available < books[idx].total：
 *      说明还有书被借走没归还，不允许删除（历史借阅记录继续保留）；
 *   3. 把下标 idx 之后的图书依次往前挪一位（books[i] = books[i+1]），
 *      然后 bookCount--，这样数组仍然连续；
 *   4. 打印“删除成功”，返回 1。
 */
int deleteBook(void)
{
    /* TODO：开发A 在此编写删除图书的代码 */
    printf("  [待实现] 删除图书 —— 负责人：开发A（book.c）\n");
    return 0;
}

/*
 * 函数名：listAllBooks
 * 功  能 ：按表格形式显示书库中的全部图书（没有图书时提示“书库为空”）。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 如果 bookCount == 0，打印“当前书库为空。”后直接 return；
 *   2. 先打印表头（序号、ISBN、书名、作者、分类、馆藏、可借、借阅次数）；
 *   3. 用 for 循环调用 printBook(&books[i]) 或自己按表格格式逐行输出；
 *   4. 最后打印一行图书总种数。
 */
void listAllBooks(void)
{
    /* TODO：开发A 在此编写显示全部图书的代码 */
    printf("  [待实现] 显示全部图书 —— 负责人：开发A（book.c）\n");
}
