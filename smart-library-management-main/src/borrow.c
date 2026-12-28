/*
 * 文件名 ：borrow.c
 * 功  能 ：借阅管理模块：借书、还书、逾期罚金计算、借阅记录显示
 * 负责人 ：开发A（组长）
 * 包含函数：borrowMenu / printRecord / calcFine / borrowBook / returnBook / listAllRecords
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
 * 实现提示（TODO）：
 *   输出：记录编号、读者证号、ISBN（可用 findBookByIsbn 查出书名一起显示，
 *         查不到说明图书已删除，显示“图书已删除”即可）、借出日期、应还日期、
 *         归还日期（returnDate == 0 时显示“未归还”）、罚金（%.2f 元）。
 *   日期是 yyyymmdd 整数，直接 printf("%d", ...) 输出即可。
 */
void printRecord(const BorrowRecord *r)
{
    /* TODO：开发A 在此编写打印一条借阅记录的代码 */
    (void)r;
    printf("  [待实现] 打印借阅记录 —— 负责人：开发A（borrow.c）\n");
}

/*
 * 函数名：calcFine
 * 功  能 ：计算逾期罚金。
 * 参  数 ：dueDate —— 应还日期（yyyymmdd）；returnDate —— 实际归还日期（yyyymmdd）
 * 返回值 ：应缴罚金（元）；未逾期返回 0.0
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. overdueDays = daysBetween(dueDate, returnDate);   // 晚还了几天
 *   2. 如果 overdueDays <= 0，返回 0.0；
 *   3. 否则返回 overdueDays * FINE_PER_DAY。
 *   （daysBetween、FINE_PER_DAY 都在 common.h / util.c 中提供，直接用）
 * 说  明 ：exportReport 也会调用本函数计算逾期预计罚金，返回值单位是“元”。
 */
double calcFine(int dueDate, int returnDate)
{
    /* TODO：开发A 在此编写罚金计算的代码 */
    (void)dueDate;
    (void)returnDate;
    printf("  [待实现] 逾期罚金计算 —— 负责人：开发A（borrow.c）\n");
    return 0.0;
}

/*
 * 函数名：borrowBook
 * 功  能 ：办理借书：依次输入读者证号和图书 ISBN，校验通过后生成一条借阅记录，
 *          同时减少图书可借数量、增加图书借阅次数和读者当前借阅数。
 * 参  数 ：无（证号和 ISBN 在函数内从键盘输入）
 * 返回值 ：1 借书成功；0 借书失败（读者不存在 / 图书不存在 / 库存不足 /
 *          已借满 MAX_BORROW 本 / 该读者已借过这本书且尚未归还 / 记录已满）
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 输入读者证号 readerId 和图书 ISBN；
 *      用 findReaderById 找读者下标 ridx，用 findBookByIsbn 找图书下标 bidx，
 *      任意一个为 -1 就打印对应提示并 return 0；
 *   2. 取出读者 r = &readers[ridx] 和图书 b = &books[bidx]，依次检查：
 *        - r->borrowedNow >= MAX_BORROW  → 提示“已达借阅上限”，return 0；
 *        - b->available <= 0             → 提示“库存不足，暂不可借”，return 0；
 *        - 遍历 records，若存在记录满足
 *          records[i].readerId == readerId && strcmp(records[i].isbn, isbn) == 0
 *          && records[i].returnDate == 0，说明已借过且没还 → 提示并 return 0；
 *        - recordCount >= MAX_RECORDS    → 提示“借阅记录已满”，return 0；
 *   3. 填写新记录 records[recordCount]：
 *        recordId   = recordCount + 1;
 *        readerId   = 读者证号;     isbn = 图书 ISBN;
 *        borrowDate = getToday();
 *        dueDate    = addDays(borrowDate, BORROW_DAYS);
 *        returnDate = 0;  fine = 0.0;
 *      然后 recordCount++；
 *   4. 更新库存和计数：b->available--； b->borrowCount++； r->borrowedNow++；
 *   5. 打印借书成功信息（书名、应还日期），返回 1。
 */
int borrowBook(void)
{
    /* TODO：开发A 在此编写借书的代码 */
    printf("  [待实现] 借书 —— 负责人：开发A（borrow.c）\n");
    return 0;
}

/*
 * 函数名：returnBook
 * 功  能 ：办理还书：输入读者证号和图书 ISBN，找到对应的未归还记录，
 *          计算逾期罚金，填写归还日期，恢复图书可借数量并减少读者当前借阅数。
 * 参  数 ：无（证号和 ISBN 在函数内从键盘输入）
 * 返回值 ：1 还书成功；0 还书失败（找不到未归还记录）
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. 输入读者证号 readerId 和图书 ISBN；
 *   2. 遍历 records 找到“readerId 相同、isbn 相同、returnDate == 0”的记录下标 k，
 *      找不到提示“没有找到该读者借这本书的未归还记录”并 return 0；
 *   3. today = getToday();
 *      fine = calcFine(records[k].dueDate, today);
 *      records[k].returnDate = today;   records[k].fine = fine;
 *   4. 用 findBookByIsbn 找到图书 b：若找到且 b->available < b->total 则 b->available++；
 *      用 findReaderById 找到读者 r：若找到且 r->borrowedNow > 0 则 r->borrowedNow--；
 *   5. 打印还书成功；如果 fine > 0，同时打印逾期天数和应缴罚金（保留两位小数）。
 */
int returnBook(void)
{
    /* TODO：开发A 在此编写还书的代码 */
    printf("  [待实现] 还书 —— 负责人：开发A（borrow.c）\n");
    return 0;
}

/*
 * 函数名：listAllRecords
 * 功  能 ：显示系统中的全部借阅记录。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 实现提示（TODO）：
 *   1. recordCount == 0 时提示“暂无借阅记录”并 return；
 *   2. 先打印表头，再用 for 循环逐条调用 printRecord(&records[i])；
 *   3. 最后打印记录总数。
 */
void listAllRecords(void)
{
    /* TODO：开发A 在此编写显示全部借阅记录的代码 */
    printf("  [待实现] 显示全部借阅记录 —— 负责人：开发A（borrow.c）\n");
}
