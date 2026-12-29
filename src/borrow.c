/*
 * 文件名 ：borrow.c
 * 功  能 ：借阅管理模块：借书、还书、逾期罚金计算、借阅记录显示、临期与逾期预警催还
 * 负责人 ：开发A（组长）
 * 包含函数：borrowMenu / printRecord / calcFine / borrowBook / returnBook /
 *           listAllRecords / showDueSummary / listDueAlerts
 * 状  态 ：开发A 已实现全部业务函数（2026-12-28）
 *
 * 核心业务规则（两人统一，写代码时严格按这个来）：
 *   1. 每位读者同时最多借 MAX_BORROW(5) 本；
 *   2. 同一读者不能重复借同一本尚未归还的书；
 *   3. 借期 BORROW_DAYS(30) 天：dueDate = 借出日期 + 30 天；
 *   4. 逾期：实际归还日期晚于应还日期才算逾期，当天归还不算；
 *   5. 罚金 = 逾期天数 × FINE_PER_DAY(0.20)，未逾期为 0，归还时写入记录的 fine 字段；
 *   6. 催还清单（联动 OJ P4）：筛选所有未归还且“已逾期 / 今天到期 / 未来 REMIND_DAYS 天内到期”
 *      的记录，按“应还日期升序 → 读者证号升序 → 书名字典序升序”排列输出。
 */
#include "common.h"

/* 催还清单排序用的临时结构体（仅本文件内部使用，不改动 common.h 里的结构体） */
typedef struct
{
    int  recordIdx;      /* 对应 records 数组中的下标 */
    int  dueDate;        /* 应还日期（排序第 1 关键字） */
    int  readerId;       /* 读者证号（排序第 2 关键字） */
    char title[60];      /* 图书书名（排序第 3 关键字） */
} DueAlertItem;

/* 静态缓冲数组：避免把大数组开在函数栈上造成栈溢出 */
static DueAlertItem alertList[MAX_RECORDS];

/*
 * 函数名：alertComesBefore
 * 功  能 ：判断催还条目 a 是否应该排在条目 b 前面（内部辅助函数）。
 * 排序规则（与 OJ P4《赵老师闭馆前的到期提醒》完全一致）：
 *   ① 应还日期更早的在前（逾期最久 → 今天到期 → 即将到期）；
 *   ② 应还日期相同时，读者证号小的在前；
 *   ③ 应还日期和读者证号都相同时，书名字典序小的在前。
 */
static int alertComesBefore(const DueAlertItem *a, const DueAlertItem *b)
{
    if (a->dueDate != b->dueDate)
    {
        return a->dueDate < b->dueDate;
    }
    if (a->readerId != b->readerId)
    {
        return a->readerId < b->readerId;
    }
    return strcmp(a->title, b->title) < 0;
}

/*
 * 函数名：borrowMenu
 * 功  能 ：借阅管理子菜单：循环显示菜单项，根据用户输入调用对应功能函数，
 *          选择 0 时返回主菜单。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A（菜单已写好，一般不需要改动）
 */
void borrowMenu(void)
{
    int choice;

    do
    {
        setTextColor(COLOR_CYAN);
        printf("\n-------------- 借阅管理 --------------\n");
        resetTextColor();
        printf("  1. 借书\n");
        printf("  2. 还书\n");
        printf("  3. 显示全部借阅记录\n");
        printf("  4. 临期与逾期催还清单\n");
        printf("  0. 返回主菜单\n");
        setTextColor(COLOR_CYAN);
        printf("--------------------------------------\n");
        resetTextColor();

        choice = inputInt("请选择功能编号：");

        switch (choice)
        {
            case 1:
                borrowBook();
                break;
            case 2:
                returnBook();
                break;
            case 3:
                listAllRecords();
                break;
            case 4:
                listDueAlerts();
                break;
            case 0:
                break;              /* 返回主菜单 */
            default:
                setTextColor(COLOR_RED);
                printf("输入有误，请重新选择！\n");
                resetTextColor();
                break;
        }

        if (choice != 0)
        {
            pauseScreen();
        }
    } while (choice != 0);
}

/*
 * 函数名：printRecord
 * 功  能 ：按统一格式打印一条借阅记录。
 * 参  数 ：r —— 指向要打印的借阅记录
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：第一行输出记录编号、读者证号、书名和 ISBN（书名用 findBookByIsbn 查，
 *          查不到说明图书已被删除）；第二行输出借出日期、应还日期、归还日期
 *          （returnDate == 0 时显示“未归还”）和罚金。
 */
void printRecord(const BorrowRecord *r)
{
    int bidx = findBookByIsbn(r->isbn);
    int daysLeft;

    printf("记录 %d | 读者 %d | 《%s》 | ISBN %s\n",
           r->recordId, r->readerId, (bidx >= 0) ? books[bidx].title : "图书已删除", r->isbn);
    printf("        借出 %d | 应还 %d | ", r->borrowDate, r->dueDate);
    if (r->returnDate == 0)
    {
        daysLeft = daysBetween(getToday(), r->dueDate);
        if (daysLeft < 0)
        {
            setTextColor(COLOR_RED);
            printf("未归还（已逾期 %d 天）", -daysLeft);
            resetTextColor();
        }
        else if (daysLeft == 0)
        {
            setTextColor(COLOR_YELLOW);
            printf("未归还（今天到期）");
            resetTextColor();
        }
        else if (daysLeft <= REMIND_DAYS)
        {
            setTextColor(COLOR_YELLOW);
            printf("未归还（%d 天后到期）", daysLeft);
            resetTextColor();
        }
        else
        {
            printf("未归还");
        }
    }
    else
    {
        setTextColor(COLOR_GREEN);
        printf("已还 %d", r->returnDate);
        resetTextColor();
    }
    printf(" | 罚金 %.2f 元\n", r->fine);
}

/*
 * 函数名：calcFine
 * 功  能 ：计算逾期罚金。
 * 参  数 ：dueDate —— 应还日期（yyyymmdd）；returnDate —— 实际归还日期（yyyymmdd）
 * 返回值 ：应缴罚金（元）；未逾期返回 0.0
 * 负责人 ：开发A
 * 思  路 ：先用 daysBetween 算出晚还了几天：大于 0 才算逾期，罚金 = 天数 × 0.20；
 *          当天归还或提前归还都返回 0.0。
 * 说  明 ：exportReport 也会调用本函数计算逾期预计罚金，返回值单位是“元”。
 */
double calcFine(int dueDate, int returnDate)
{
    int overdueDays = daysBetween(dueDate, returnDate);

    if (overdueDays <= 0)
    {
        return 0.0;
    }
    return overdueDays * FINE_PER_DAY;
}

/*
 * 函数名：borrowBook
 * 功  能 ：办理借书：依次输入读者证号和图书 ISBN，校验通过后生成一条借阅记录，
 *          同时减少图书可借数量、增加图书借阅次数和读者当前借阅数。
 * 参  数 ：无（证号和 ISBN 在函数内从键盘输入）
 * 返回值 ：1 借书成功；0 借书失败（读者不存在 / 图书不存在 / 库存不足 /
 *          已借满 MAX_BORROW 本 / 该读者已借过这本书且尚未归还 / 记录已满）
 * 负责人 ：开发A
 * 思  路 ：① 用 findReaderById、findBookByIsbn 确认读者和图书都存在；
 *          ② 依次检查借阅上限、库存、是否重复借、记录容量；
 *          ③ 在 records 末尾写入新记录（借出日期取今天，应还日期 = 今天 + 30 天）；
 *          ④ 更新图书可借数量、借阅次数和读者当前借阅数。
 */
int borrowBook(void)
{
    int readerId;
    char isbn[20];
    int ridx;
    int bidx;
    int i;
    Reader *r;                   /* 指向借书的读者 */
    Book *b;                     /* 指向被借的图书 */
    BorrowRecord *rec;           /* 指向新生成的借阅记录 */

    readerId = inputInt("请输入读者证号：");
    ridx = findReaderById(readerId);
    if (ridx == -1)
    {
        setTextColor(COLOR_RED);
        printf("未找到证号为 %d 的读者，借书失败。\n", readerId);
        resetTextColor();
        return 0;
    }

    inputLine("请输入图书 ISBN：", isbn, sizeof(isbn));
    bidx = findBookByIsbn(isbn);
    if (bidx == -1)
    {
        setTextColor(COLOR_RED);
        printf("未找到 ISBN 为 %s 的图书，借书失败。\n", isbn);
        resetTextColor();
        return 0;
    }

    r = &readers[ridx];
    b = &books[bidx];

    if (r->borrowedNow >= MAX_BORROW)
    {
        setTextColor(COLOR_RED);
        printf("读者 %s（证号 %d）已借满 %d 本，不能再借。\n", r->name, readerId, MAX_BORROW);
        resetTextColor();
        return 0;
    }
    if (b->available <= 0)
    {
        setTextColor(COLOR_RED);
        printf("《%s》库存不足，暂不可借。\n", b->title);
        resetTextColor();
        return 0;
    }
    for (i = 0; i < recordCount; i++)
    {
        if (records[i].readerId == readerId && records[i].returnDate == 0
            && strcmp(records[i].isbn, isbn) == 0)
        {
            setTextColor(COLOR_RED);
            printf("读者 %s 已借过《%s》且尚未归还，不能重复借。\n", r->name, b->title);
            resetTextColor();
            return 0;
        }
    }
    if (recordCount >= MAX_RECORDS)
    {
        setTextColor(COLOR_RED);
        printf("借阅记录已满（最多 %d 条），借书失败。\n", MAX_RECORDS);
        resetTextColor();
        return 0;
    }

    /* 写入新记录 */
    rec = &records[recordCount];
    rec->recordId = recordCount + 1;                  /* 编号从 1 开始递增 */
    rec->readerId = readerId;
    strcpy(rec->isbn, isbn);
    rec->borrowDate = getToday();
    rec->dueDate = addDays(rec->borrowDate, BORROW_DAYS);
    rec->returnDate = 0;                              /* 0 表示尚未归还 */
    rec->fine = 0.0;
    recordCount++;

    /* 更新库存与计数 */
    b->available--;
    b->borrowCount++;
    r->borrowedNow++;

    setTextColor(COLOR_GREEN);
    printf("借书成功：读者 %s（证号 %d）借阅《%s》，应还日期 %d。\n",
           r->name, readerId, b->title, rec->dueDate);
    resetTextColor();
    return 1;
}

/*
 * 函数名：returnBook
 * 功  能 ：办理还书：输入读者证号和图书 ISBN，找到对应的未归还记录，
 *          计算逾期罚金，填写归还日期，恢复图书可借数量并减少读者当前借阅数。
 * 参  数 ：无（证号和 ISBN 在函数内从键盘输入）
 * 返回值 ：1 还书成功；0 还书失败（找不到未归还记录）
 * 负责人 ：开发A
 * 思  路 ：① 在 records 中查找“读者证号相同、ISBN 相同、returnDate == 0”的记录；
 *          ② 用今天日期和 calcFine 算出罚金，写入归还日期和罚金；
 *          ③ 图书 available 加 1（不超过 total），读者 borrowedNow 减 1（不小于 0）；
 *          ④ 打印结果，逾期时同时提示逾期天数和应缴罚金。
 */
int returnBook(void)
{
    int readerId;
    char isbn[20];
    int today;
    int k = -1;                  /* 未归还记录的下标，-1 表示还没找到 */
    int i;
    int overdueDays;
    double fine;
    BorrowRecord *rec;
    int bidx;
    int ridx;

    readerId = inputInt("请输入读者证号：");
    inputLine("请输入图书 ISBN：", isbn, sizeof(isbn));

    /* 查找未归还记录 */
    for (i = 0; i < recordCount; i++)
    {
        if (records[i].readerId == readerId && records[i].returnDate == 0
            && strcmp(records[i].isbn, isbn) == 0)
        {
            k = i;
            break;
        }
    }
    if (k == -1)
    {
        setTextColor(COLOR_RED);
        printf("没有找到证号 %d 借阅 ISBN %s 的未归还记录，还书失败。\n", readerId, isbn);
        resetTextColor();
        return 0;
    }

    /* 计算罚金并填写归还信息 */
    today = getToday();
    rec = &records[k];
    overdueDays = daysBetween(rec->dueDate, today);
    fine = calcFine(rec->dueDate, today);
    rec->returnDate = today;
    rec->fine = fine;

    /* 恢复库存与读者借阅数（带上下限保护，防止数据异常时越界） */
    bidx = findBookByIsbn(isbn);
    if (bidx != -1 && books[bidx].available < books[bidx].total)
    {
        books[bidx].available++;
    }
    ridx = findReaderById(readerId);
    if (ridx != -1 && readers[ridx].borrowedNow > 0)
    {
        readers[ridx].borrowedNow--;
    }

    setTextColor(COLOR_GREEN);
    printf("还书成功：记录 %d 已归还。\n", rec->recordId);
    resetTextColor();
    if (fine > 0)
    {
        setTextColor(COLOR_RED);
        printf("逾期 %d 天，应缴罚金 %.2f 元。\n", overdueDays, fine);
        resetTextColor();
    }
    else
    {
        setTextColor(COLOR_GREEN);
        printf("按时归还，罚金 0.00 元。\n");
        resetTextColor();
    }
    return 1;
}

/*
 * 函数名：listAllRecords
 * 功  能 ：显示系统中的全部借阅记录。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：没有记录时给出提示；否则打印表头，再循环调用 printRecord 逐条输出。
 */
void listAllRecords(void)
{
    int i;

    if (recordCount == 0)
    {
        printf("暂无借阅记录。\n");
        return;
    }

    setTextColor(COLOR_CYAN);
    printf("================ 全部借阅记录（共 %d 条） ================\n", recordCount);
    resetTextColor();
    for (i = 0; i < recordCount; i++)
    {
        printRecord(&records[i]);
    }
    setTextColor(COLOR_CYAN);
    printf("=========================================================\n");
    resetTextColor();
}

/*
 * 函数名：showDueSummary
 * 功  能 ：开机主动预警看板：在程序启动加载数据后自动扫描全部未归还记录，
 *          统计并醒目提示“已逾期”“今天到期”“未来 REMIND_DAYS 天内到期”的条数。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：遍历 records 数组，只看 returnDate == 0 的未归还记录；
 *          用 daysLeft = daysBetween(today, dueDate) 判断距离应还日还剩几天：
 *          daysLeft < 0 表示已逾期，== 0 表示今天到期，1..REMIND_DAYS 表示临期。
 */
void showDueSummary(void)
{
    int today = getToday();
    int i;
    int overdueCount = 0;
    int dueTodayCount = 0;
    int soonCount = 0;
    double estFineTotal = 0.0;

    for (i = 0; i < recordCount; i++)
    {
        int daysLeft;

        if (records[i].returnDate != 0)
        {
            continue;
        }
        daysLeft = daysBetween(today, records[i].dueDate);
        if (daysLeft < 0)
        {
            overdueCount++;
            estFineTotal += calcFine(records[i].dueDate, today);
        }
        else if (daysLeft == 0)
        {
            dueTodayCount++;
        }
        else if (daysLeft <= REMIND_DAYS)
        {
            soonCount++;
        }
    }

    if (overdueCount == 0 && dueTodayCount == 0 && soonCount == 0)
    {
        setTextColor(COLOR_GREEN);
        printf("【智慧提醒】当前所有在借图书均状态良好，无逾期或 %d 天内到期记录。\n", REMIND_DAYS);
        resetTextColor();
        return;
    }

    setTextColor(overdueCount > 0 ? COLOR_RED : COLOR_YELLOW);
    printf("\n==================== 【智慧到期预警看板】 ====================\n");
    resetTextColor();
    if (overdueCount > 0)
    {
        setTextColor(COLOR_RED);
        printf("  [已逾期]    %d 条（预计罚金合计 %.2f 元）\n", overdueCount, estFineTotal);
        resetTextColor();
    }
    if (dueTodayCount > 0)
    {
        setTextColor(COLOR_YELLOW);
        printf("  [今天到期]  %d 条\n", dueTodayCount);
        resetTextColor();
    }
    if (soonCount > 0)
    {
        setTextColor(COLOR_YELLOW);
        printf("  [临期提醒]  %d 条将在未来 %d 天内到期\n", soonCount, REMIND_DAYS);
        resetTextColor();
    }
    printf("  提示：请进入“3. 借阅管理 → 4. 临期与逾期催还清单”查看读者电话并催还。\n");
    setTextColor(overdueCount > 0 ? COLOR_RED : COLOR_YELLOW);
    printf("==============================================================\n");
    resetTextColor();
}

/*
 * 函数名：listDueAlerts
 * 功  能 ：临期与逾期催还清单（联动 OJ P4《赵老师闭馆前的到期提醒》）：
 *          筛选所有未归还且“已逾期 / 今天到期 / 未来 REMIND_DAYS 天内到期”的记录，
 *          按“应还日期升序 → 读者证号升序 → 书名字典序升序”排序输出，
 *          同时关联显示读者姓名、联系电话和预计罚金，方便管理员直接催还。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：① 遍历 records 筛选出符合条件的条目，存入静态数组 alertList；
 *          ② 用冒泡排序 + alertComesBefore 按三关键字升序排列；
 *          ③ 逐条用 findReaderById 取出读者姓名和手机号，按紧迫程度分色输出。
 */
void listDueAlerts(void)
{
    int today = getToday();
    int i;
    int j;
    int count = 0;
    int overdueCount = 0;
    int dueTodayCount = 0;
    int soonCount = 0;
    double estFineTotal = 0.0;

    /* 第 1 步：筛选需要提醒的未归还记录 */
    for (i = 0; i < recordCount; i++)
    {
        int daysLeft;
        int bidx;

        if (records[i].returnDate != 0)
        {
            continue;
        }
        daysLeft = daysBetween(today, records[i].dueDate);
        if (daysLeft <= REMIND_DAYS)
        {
            bidx = findBookByIsbn(records[i].isbn);
            alertList[count].recordIdx = i;
            alertList[count].dueDate = records[i].dueDate;
            alertList[count].readerId = records[i].readerId;
            strcpy(alertList[count].title, (bidx >= 0) ? books[bidx].title : "图书已删除");
            count++;
        }
    }

    if (count == 0)
    {
        setTextColor(COLOR_GREEN);
        printf("当前没有已逾期或未来 %d 天内到期的未归还记录。\n", REMIND_DAYS);
        resetTextColor();
        return;
    }

    /* 第 2 步：冒泡排序（应还日期升序 → 读者证号升序 → 书名字典序升序） */
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if (alertComesBefore(&alertList[j + 1], &alertList[j]))
            {
                DueAlertItem temp = alertList[j];
                alertList[j] = alertList[j + 1];
                alertList[j + 1] = temp;
            }
        }
    }

    /* 第 3 步：按优先级分色输出催还清单（附读者电话与预计罚金） */
    setTextColor(COLOR_CYAN);
    printf("================ 临期与逾期催还清单（今天：%d，共 %d 条） ================\n",
           today, count);
    resetTextColor();

    for (i = 0; i < count; i++)
    {
        const BorrowRecord *rec = &records[alertList[i].recordIdx];
        int ridx = findReaderById(rec->readerId);
        const char *readerName = (ridx >= 0) ? readers[ridx].name : "未知读者";
        const char *readerPhone = (ridx >= 0) ? readers[ridx].phone : "无";
        int daysLeft = daysBetween(today, rec->dueDate);

        printf("[%d] ", i + 1);
        if (daysLeft < 0)
        {
            double estFine = calcFine(rec->dueDate, today);
            overdueCount++;
            estFineTotal += estFine;
            setTextColor(COLOR_RED);
            printf("[已逾期 %d 天 | 预计罚金 %.2f 元]", -daysLeft, estFine);
            resetTextColor();
        }
        else if (daysLeft == 0)
        {
            dueTodayCount++;
            setTextColor(COLOR_YELLOW);
            printf("[今天到期]");
            resetTextColor();
        }
        else
        {
            soonCount++;
            setTextColor(COLOR_YELLOW);
            printf("[%d 天后到期]", daysLeft);
            resetTextColor();
        }

        printf(" 应还 %d | 记录 %d\n", rec->dueDate, rec->recordId);
        printf("    读者 %d（%s，电话：%s） | 《%s》（ISBN %s）\n",
               rec->readerId, readerName, readerPhone, alertList[i].title, rec->isbn);
    }

    setTextColor(COLOR_CYAN);
    printf("------------------------------------------------------------------------\n");
    resetTextColor();
    printf("汇总：已逾期 %d 条，今天到期 %d 条，未来 %d 天内到期 %d 条，预计罚金合计 %.2f 元。\n",
           overdueCount, dueTodayCount, REMIND_DAYS, soonCount, estFineTotal);
}
