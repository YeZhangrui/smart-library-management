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
 */
void printReader(const Reader *r)
{
    if (r == NULL)
    {
        printf("读者信息不存在\n");
        return;
    }

    printf("证号：%d | 姓名：%s | 电话：%s | 当前借阅：%d 本\n", r->id, r->name, r->phone, r->borrowedNow);
    return;
}

/*
 * 函数名：findReaderById
 * 功  能 ：按读者证号精确查找读者。
 * 参  数 ：id —— 读者证号
 * 返回值 ：找到返回该读者在 readers 数组中的下标（0 ~ readerCount-1）；找不到返回 -1
 * 负责人 ：开发B
 */
int findReaderById(int id)
{
    int i;

    for (i = 0; i < readerCount; ++i)
    {
        if (readers[i].id == id)
        {
            return i;
        }
    }
    
    return -1;
}

/*
 * 函数名：addReader
 * 功  能 ：注册新读者：输入姓名和电话，系统自动生成读者证号。
 * 参  数 ：无（姓名、电话在函数内从键盘输入）
 * 返回值 ：1 注册成功；0 注册失败（读者已满 / 姓名或电话为空或格式不合法）
 * 负责人 ：开发B
 */
int addReader(void)
{
    char name[30];
    char phone[15];
    int i;
    int id;

    if (readerCount >= MAX_READERS)
    {
        printf("读者人数已达上限\n");
        return 0;
    }
    
    inputLine("请输入姓名：", name, sizeof name);
    inputLine("请输入手机号：", phone, sizeof phone);

    if (name[0] == '\0')
    {
        printf("姓名不能为空\n");
        return 0;
    }

    if (strlen(phone) != 11)
    {
        printf("手机号必须为11位\n");
        return 0;
    }

    for (i = 0; i < 11; ++i)
    {
        if (phone[i] < '0' || phone[i] > '9')
        {
            printf("手机号每一位都必须为数字\n");
            return 0;
        }
    }
    
    if (readerCount == 0)
    {
        id = 1001;
    }
    else
    {
        id = readers[readerCount - 1].id + 1;
    }
    
    readers[readerCount].id = id;
    strcpy(readers[readerCount].name, name);
    strcpy(readers[readerCount].phone, phone);
    readers[readerCount].borrowedNow = 0;

    ++readerCount;

    printf("注册成功，读者证号为 %d\n", id);
    return 1;
}

/*
 * 函数名：listAllReaders
 * 功  能 ：按表格形式显示全部读者（没有读者时提示“暂无读者”）。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发B
 */
void listAllReaders(void)
{
    int i;

    if (readerCount == 0)
    {
        printf("当前没有注册读者\n");
        return;
    }

    printf("%-6s %-12s %-30s %-15s %s\n", "序号", "读者证号", "姓名", "电话", "当前借阅数量");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < readerCount; ++i)
    {
        printf("%-6d %-12d %-30s %-15s %d 本\n", i + 1, readers[i].id, readers[i].name, readers[i].phone, readers[i].borrowedNow);
    }
    printf("--------------------------------------------------------------\n");
    printf("共 %d 位读者\n", readerCount);

    return;
}
