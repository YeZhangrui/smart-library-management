/*
 * 文件名 ：stats.c
 * 功  能 ：统计与排行模块：热门图书排行榜、导出统计报表
 * 负责人 ：开发B
 * 包含函数：statsMenu / showHotRanking / exportReport
 *
 * 本模块是系统的“智慧”亮点，也是 OJ 题《借阅排行榜》的算法来源：
 *   - 排行榜：结构体数组按多关键字排序（借阅次数降序，ISBN 升序）；
 *   - 报表  ：把馆藏汇总、借阅汇总、热门前 10、逾期未还清单写入文本文件 report.txt，
 *             实现“系统输出用文件保留”。
 */
#include "common.h"

/*
 * 函数名：statsMenu
 * 功  能 ：统计与排行子菜单：循环显示菜单项，根据用户输入调用对应功能函数，
 *          选择 0 时返回主菜单。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发B（菜单已写好，一般不需要改动）
 */
void statsMenu(void)
{
    int choice;

    do
    {
        printf("\n------------ 统计与排行 ------------\n");
        printf("  1. 热门图书排行榜\n");
        printf("  2. 导出统计报表（report.txt）\n");
        printf("  0. 返回主菜单\n");
        printf("------------------------------------\n");

        choice = inputInt("请选择功能编号：");

        switch (choice)
        {
            case 1:
                showHotRanking();
                break;
            case 2:
                exportReport();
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
 * 函数名：showHotRanking
 * 功  能 ：热门图书排行榜：输入要显示的榜单长度 k，按下面规则排序后输出前 k 名。
 * 排序规则：
 *   ① 借阅次数 borrowCount 多的排在前面；
 *   ② 借阅次数相同时，ISBN 字典序小的排在前面（strcmp(a, b) < 0 表示 a 小）；
 * 参  数 ：无（k 在函数内从键盘输入）
 * 返回值 ：无
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   1. bookCount == 0 时提示“书库为空，暂无排行”并 return；
 *   2. 输入 k；若 k < 1，提示后直接 return；若 k > bookCount，提示并把 k 改为 bookCount；
 *   3. 定义临时数组 Book temp[MAX_BOOKS]，把 books 前 bookCount 本复制进去
 *      （排序 temp 不会打乱原来的书库顺序）；
 *   4. 对 temp 排序，可以使用冒泡排序或选择排序，比较规则写成：
 *          temp[j] 应该排在 temp[j-1] 前面  ⇔
 *          (temp[j].borrowCount > temp[j-1].borrowCount) ||
 *          (temp[j].borrowCount == temp[j-1].borrowCount &&
 *           strcmp(temp[j].isbn, temp[j-1].isbn) < 0)
 *   5. 打印表头，再输出前 k 名：
 *        名次. 《书名》 ISBN：xxx  借阅次数：n 次  可借：a/t 本
 */
void showHotRanking(void)
{
    Book temp[MAX_BOOKS];
    Book swap;
    int k;
    int i, j;
    int best;

    if (bookCount == 0)
    {
        printf("书库为空，暂无排行\n");
        return;
    }

    k = inputInt("请输入要显示的榜单长度：");
    if (k < 1)
    {
        printf("榜单长度必须大于 0\n");
        return;
    }
    if (k > bookCount)
    {
        printf("榜单长度超过图书种数 %d，将只显示 %d 名\n", bookCount, bookCount);
        k = bookCount;
    }
    
    for (i = 0; i < bookCount; ++i)
    {
        temp[i] = books[i];
    }
    
    for (i = 0; i < bookCount - 1; ++i)
    {
        best = i;

        for (j = i + 1; j < bookCount; ++j)
        {
            if (temp[j].borrowCount > temp[best].borrowCount ||
                (temp[j].borrowCount == temp[best].borrowCount &&
                    strcmp(temp[j].isbn, temp[best].isbn) < 0))
            {
                best = j;
            }
        }

        if (best != i)
        {
            swap = temp[i];
            temp[i] = temp[best];
            temp[best] = swap;
        }
    }

    printf("\n---------------- 热门图书排行榜前 %d 名 ----------------\n", k);
    printf("名次 | 书名 | ISBN | 借阅次数 | 可借\n");

    for (i = 0; i < k; ++i)
    {
        printf("%d. 《%s》 ISBN：%s  借阅次数：%d 次  可借：%d/%d 本\n",
            i + 1, temp[i].title, temp[i].isbn, temp[i].borrowCount, temp[i].available, temp[i].total);
    }

    return;
}

/*
 * 函数名：exportReport
 * 功  能 ：把统计报表写入文本文件 report.txt（用“w”方式打开，覆盖旧报表），
 *          并同时在屏幕上提示报表已生成。
 * 报表内容（严格按以下四部分顺序写）：
 *   【标题】智慧图书管理系统 - 统计报表，以及 生成日期：getToday()
 *   一、馆藏与借阅统计
 *        图书种数 bookCount；馆藏总册数 Σ total；可借册数 Σ available；
 *        借出未还册数 Σ (total - available)；读者人数 readerCount；
 *        借阅记录总数 recordCount；未归还数（returnDate == 0）；
 *        已归还数（returnDate != 0）；已收罚金合计 = Σ fine。
 *   二、热门图书前 10 名
 *        把 books 复制到临时数组，按“borrowCount 降序、ISBN 升序”排序，
 *        输出前 min(10, bookCount) 名：名次. 《书名》 ISBN 借阅 n 次。
 *   三、逾期未还清单
 *        条件：records[i].returnDate == 0 且 daysBetween(dueDate, getToday()) > 0；
 *        每条输出：记录编号、读者证号、ISBN、书名（用 findBookByIsbn 查找，
 *        查不到写“图书已删除”）、应还日期、逾期天数、预计罚金（calcFine(dueDate, 今天)）；
 *        没有逾期记录时写一行“无”。
 * 参  数 ：无
 * 返回值 ：1 导出成功；0 导出失败（文件无法创建）
 * 负责人 ：开发B
 * 实现提示（TODO）：
 *   1. FILE *fp = fopen(REPORT_FILE, "w"); 若 fp == NULL 提示失败并 return 0；
 *   2. 用 fprintf(fp, ...) 逐项写入上面四部分内容，日期用 getToday()；
 *   3. fclose(fp) 后，在屏幕上打印“统计报表已生成：report.txt”，return 1。
 *   4. 排序和统计代码比较长，可以在本文件里写 static 辅助函数拆开
 *      （例如 static void sortTemp(...)），注意不要修改 common.h。
 */
static void sortBooksForReport(Book arr[], int n)
{
    Book tmp;
    int i;
    int j;
    int best;

    for (i = 0; i < n - 1; i++)
    {
        best = i;

        for (j = i + 1; j < n; j++)
        {
            if (arr[j].borrowCount > arr[best].borrowCount ||
                (arr[j].borrowCount == arr[best].borrowCount &&
                 strcmp(arr[j].isbn, arr[best].isbn) < 0))
            {
                best = j;
            }
        }

        if (best != i)
        {
            tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

int exportReport(void)
{
    FILE *fp;
    Book temp[MAX_BOOKS];
    int today;
    int totalCopies = 0;
    int availableCopies = 0;
    int notReturned = 0;
    int topCount;
    int bookIndex;
    int overdueDays;
    int hasOverdue = 0;
    int writeFailed;
    int i;
    const char *title;
    double fineTotal = 0.0;

    fp = fopen(REPORT_FILE, "w");
    if (fp == NULL)
    {
        printf("无法创建统计报表文件 %s\n", REPORT_FILE);
        return 0;
    }

    today = getToday();

    /* 统计馆藏和借阅汇总 */
    for (i = 0; i < bookCount; i++)
    {
        totalCopies += books[i].total;
        availableCopies += books[i].available;
    }

    for (i = 0; i < recordCount; i++)
    {
        fineTotal += records[i].fine;

        if (records[i].returnDate == 0)
        {
            notReturned++;
        }
    }

    /* 标题 */
    fprintf(fp, "智慧图书管理系统 - 统计报表\n");
    fprintf(fp, "生成日期：%d\n\n", today);

    /* 一、馆藏与借阅统计 */
    fprintf(fp, "一、馆藏与借阅统计\n");
    fprintf(fp, "图书种数：%d\n", bookCount);
    fprintf(fp, "馆藏总册数：%d\n", totalCopies);
    fprintf(fp, "可借册数：%d\n", availableCopies);
    fprintf(fp, "借出未还册数：%d\n", totalCopies - availableCopies);
    fprintf(fp, "读者人数：%d\n", readerCount);
    fprintf(fp, "借阅记录总数：%d\n", recordCount);
    fprintf(fp, "未归还数：%d\n", notReturned);
    fprintf(fp, "已归还数：%d\n", recordCount - notReturned);
    fprintf(fp, "已收罚金合计：%.2f 元\n\n", fineTotal);

    /* 二、热门图书前 10 名 */
    for (i = 0; i < bookCount; i++)
    {
        temp[i] = books[i];
    }
    sortBooksForReport(temp, bookCount);

    topCount = bookCount < 10 ? bookCount : 10;

    fprintf(fp, "二、热门图书前 10 名\n");
    if (topCount == 0)
    {
        fprintf(fp, "无\n");
    }
    else
    {
        for (i = 0; i < topCount; i++)
        {
            fprintf(fp, "%d. 《%s》 ISBN：%s 借阅 %d 次\n",
                    i + 1,
                    temp[i].title,
                    temp[i].isbn,
                    temp[i].borrowCount);
        }
    }
    fprintf(fp, "\n");

    /* 三、逾期未还清单 */
    fprintf(fp, "三、逾期未还清单\n");

    for (i = 0; i < recordCount; i++)
    {
        if (records[i].returnDate == 0)
        {
            overdueDays = daysBetween(records[i].dueDate, today);

            if (overdueDays > 0)
            {
                hasOverdue = 1;

                bookIndex = findBookByIsbn(records[i].isbn);
                if (bookIndex >= 0)
                {
                    title = books[bookIndex].title;
                }
                else
                {
                    title = "图书已删除";
                }

                fprintf(fp,
                        "记录编号：%d | 读者证号：%d | ISBN：%s | 书名：%s | "
                        "应还日期：%d | 逾期天数：%d 天 | 预计罚金：%.2f 元\n",
                        records[i].recordId,
                        records[i].readerId,
                        records[i].isbn,
                        title,
                        records[i].dueDate,
                        overdueDays,
                        calcFine(records[i].dueDate, today));
            }
        }
    }

    if (!hasOverdue)
    {
        fprintf(fp, "无\n");
    }

    /* 先检查写入错误，再关闭文件 */
    writeFailed = ferror(fp);
    if (fclose(fp) != 0)
    {
        writeFailed = 1;
    }

    if (writeFailed)
    {
        printf("统计报表写入失败。\n");
        return 0;
    }

    printf("统计报表已生成：%s\n", REPORT_FILE);
    return 1;
}
