/*
 * 文件名 ：reader.c
 * 功  能 ：读者管理模块：读者注册、按证号查询、显示全部
 * 负责人 ：开发B
 * 包含函数：readerMenu / printReader / findReaderById / addReader / listAllReaders
 * 完成标准：子菜单每一项都能正确运行；证号自动生成且不重复（从 1001 起递增）。
 */
#include "common.h"

/*
 * 函数名：readerMenu
 * 功  能 ：读者管理子菜单：循环显示菜单项，根据用户输入调用对应功能函数，
 *          选择 0 时返回主菜单。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发B（菜单已写好，一般不需要改动）
 */
void readerMenu(void)
{
    int choice;

    do
    {
        printf("\n-------------- 读者管理 --------------\n");
        printf("  1. 注册读者\n");
        printf("  2. 按读者证号查询\n");
        printf("  3. 显示全部读者\n");
        printf("  0. 返回主菜单\n");
        printf("--------------------------------------\n");

        choice = inputInt("请选择功能编号：");

        switch (choice)
        {
            case 1:
                addReader();
                break;
            case 2:
            {
                int id;
                int idx;

                id = inputInt("请输入要查询的读者证号：");
                idx = findReaderById(id);
                if (idx >= 0)
                {
                    printReader(&readers[idx]);
                }
                else
                {
                    printf("未找到证号为 %d 的读者。\n", id);
                }
                break;
            }
            case 3:
                listAllReaders();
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
 * 函数名：printReader
 * 功  能 ：按统一格式打印一位读者的信息。
 * 参  数 ：r —— 指向要打印的读者
 * 返回值 ：无
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   用 printf 输出：读者证号、姓名、电话、当前借阅数量（borrowedNow 本）。
 *   例如：证号：1001 | 姓名：张三 | 电话：13800000000 | 当前借阅：2 本
 */
void printReader(const Reader *r)
{
    /* TODO：开发B 在此编写打印一位读者的代码 */
    (void)r;
    printf("  [待实现] 打印读者信息 —— 负责人：开发B（reader.c）\n");
}

/*
 * 函数名：findReaderById
 * 功  能 ：按读者证号精确查找读者。
 * 参  数 ：id —— 读者证号
 * 返回值 ：找到返回该读者在 readers 数组中的下标（0 ~ readerCount-1）；找不到返回 -1
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   遍历 i = 0 到 readerCount - 1，如果 readers[i].id == id 就返回 i；
 *   循环结束后返回 -1。
 * 说  明 ：借阅模块也会调用本函数，返回值约定不能改。
 */
int findReaderById(int id)
{
    /* TODO：开发B 在此编写按证号查找读者的代码 */
    (void)id;
    printf("  [待实现] 按证号查找读者 —— 负责人：开发B（reader.c）\n");
    return -1;
}

/*
 * 函数名：addReader
 * 功  能 ：注册新读者：输入姓名和电话，系统自动生成读者证号。
 * 参  数 ：无（姓名、电话在函数内从键盘输入）
 * 返回值 ：1 注册成功；0 注册失败（读者已满 / 姓名或电话为空或格式不合法）
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   1. 先判断 readerCount >= MAX_READERS，满了提示“读者人数已达上限”并返回 0；
 *   2. 用 inputLine 读入姓名 name 和电话 phone；
 *   3. 校验：姓名不能为空；电话要求长度为 11 位且每一位都是数字
 *      （用 strlen 和 for 循环逐个判断字符是否在 '0' ~ '9' 之间）；
 *   4. 生成证号：
 *        第一位读者：id = 1001；之后每一位：id = 上一位读者.id + 1
 *        （即：readerCount == 0 时取 1001，否则取 readers[readerCount-1].id + 1）
 *   5. 存入 readers[readerCount]：id、name、phone，borrowedNow = 0；
 *      readerCount++；打印“注册成功，读者证号为 XXXX”，返回 1。
 */
int addReader(void)
{
    /* TODO：开发B 在此编写注册读者的代码 */
    printf("  [待实现] 注册读者 —— 负责人：开发B（reader.c）\n");
    return 0;
}

/*
 * 函数名：listAllReaders
 * 功  能 ：按表格形式显示全部读者（没有读者时提示“暂无读者”）。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   1. 如果 readerCount == 0，打印“当前没有注册读者。”后 return；
 *   2. 先打印表头（序号、读者证号、姓名、电话、当前借阅数量）；
 *   3. 循环调用 printReader(&readers[i]) 或逐行按表格输出；
 *   4. 最后打印读者总人数。
 */
void listAllReaders(void)
{
    /* TODO：开发B 在此编写显示全部读者的代码 */
    printf("  [待实现] 显示全部读者 —— 负责人：开发B（reader.c）\n");
}
