/*
 * 文件名 ：gen_data.c
 * 功  能 ：生成《借阅排行榜》正式测试数据（n = 1000, k = 500）
 * 用  法 ：gen_data.exe > in.txt
 * 说  明 ：固定随机种子 2026，保证每次生成的数据完全一样；
 *          借阅次数用 rand() % 500，会产生大量并列，用来测试“次数相同按 ISBN 升序”的规则。
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n = 1000;
    int k = 500;
    int i;

    srand(2026);   /* 固定随机种子 */

    printf("%d %d\n", n, k);
    for (i = 1; i <= n; i++)
    {
        /* ISBN = 9787 + 9 位序号（13 位，互不相同） */
        /* 书名 = 图书001 ~ 图书1000（不含空格） */
        /* 借阅次数 = 0 ~ 499 的随机整数 */
        printf("9787%09d 图书%03d %d\n", i, i, rand() % 500);
    }
    return 0;
}
