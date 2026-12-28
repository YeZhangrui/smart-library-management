/*
 * 文件名 ：borrow.c
 * 功  能 ：借阅管理模块：借书、还书、逾期罚金计算、借阅记录显示
 * 负责人 ：开发A（组长）
 * 包含函数：borrowMenu / printRecord / calcFine / borrowBook / returnBook / listAllRecords
 * 状  态 ：开发A 已实现全部 5 个业务函数（2026-12-28）
 *
 * 核心业务规则（两人统一，写代码时严格按这个来）：
 *   1. 每位读者同时最多借 MAX_BORROW(5) 本；
 *   2. 同一读者不能重复借同一本尚未归还的书；
 *   3. 借期 BORROW_DAYS(30) 天：dueDate = 借出日期 + 30 天；
 *   4. 逾期：实际归还日期晚于应还日期才算逾期，当天归还不算；
 *   5. 罚金 = 逾期天数 × FINE_PER_DAY(0.20)，未逾期为 0，归还时写入记录的 fine 字段。
 */
#include "common.h"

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
        printf("\n-------------- 借阅管理 --------------\n");
        printf("  1. 借书\n");
        printf("  2. 还书\n");
        printf("  3. 显示全部借阅记录\n");
        printf("  0. 返回主菜单\n");
        printf("--------------------------------------\n");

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

    printf("记录 %d | 读者 %d | 《%s》 | ISBN %s\n",
           r->recordId, r->readerId, (bidx >= 0) ? books[bidx].title : "图书已删除", r->isbn);
    printf("        借出 %d | 应还 %d | ", r->borrowDate, r->dueDate);
    if (r->returnDate == 0)
    {
        printf("未归还");
    }
    else
    {
        printf("已还 %d", r->returnDate);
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
        printf("未找到证号为 %d 的读者，借书失败。\n", readerId);
        return 0;
    }

    inputLine("请输入图书 ISBN：", isbn, sizeof(isbn));
    bidx = findBookByIsbn(isbn);
    if (bidx == -1)
    {
        printf("未找到 ISBN 为 %s 的图书，借书失败。\n", isbn);
        return 0;
    }

    r = &readers[ridx];
    b = &books[bidx];

    if (r->borrowedNow >= MAX_BORROW)
    {
        printf("读者 %s（证号 %d）已借满 %d 本，不能再借。\n", r->name, readerId, MAX_BORROW);
        return 0;
    }
    if (b->available <= 0)
    {
        printf("《%s》库存不足，暂不可借。\n", b->title);
        return 0;
    }
    for (i = 0; i < recordCount; i++)
    {
        if (records[i].readerId == readerId && records[i].returnDate == 0
            && strcmp(records[i].isbn, isbn) == 0)
        {
            printf("读者 %s 已借过《%s》且尚未归还，不能重复借。\n", r->name, b->title);
            return 0;
        }
    }
    if (recordCount >= MAX_RECORDS)
    {
        printf("借阅记录已满（最多 %d 条），借书失败。\n", MAX_RECORDS);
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

    printf("借书成功：读者 %s（证号 %d）借阅《%s》，应还日期 %d。\n",
           r->name, readerId, b->title, rec->dueDate);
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
        printf("没有找到证号 %d 借阅 ISBN %s 的未归还记录，还书失败。\n", readerId, isbn);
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

    printf("还书成功：记录 %d 已归还。\n", rec->recordId);
    if (fine > 0)
    {
        printf("逾期 %d 天，应缴罚金 %.2f 元。\n", overdueDays, fine);
    }
    else
    {
        printf("按时归还，罚金 0.00 元。\n");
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

    printf("================ 全部借阅记录（共 %d 条） ================\n", recordCount);
    for (i = 0; i < recordCount; i++)
    {
        printRecord(&records[i]);
    }
    printf("=========================================================\n");
}
