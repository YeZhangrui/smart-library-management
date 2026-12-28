/*
 * 文件名 ：solution.c
 * 功  能 ：OJ 题目《借阅排行榜》参考代码（C 语言，大一水平）
 * 思  路 ：结构体数组 + 冒泡排序
 *          排序规则：借阅次数降序；次数相同时 ISBN 字典序升序
 * 作  者 ：第 ____ 组
 */
#include <stdio.h>
#include <string.h>

#define MAXN 1000

/* 图书结构体：isbn 最长 19 位，title 最长 50 个字节（汉字占多个字节，留足空间） */
typedef struct
{
    char isbn[24];
    char title[64];
    int  count;
} Book;

Book a[MAXN];   /* 保存全部图书 */

/*
 * 函数名：comesBefore
 * 功  能 ：判断图书 x 是否应该排在图书 y 的前面。
 * 返回值：1 表示应排在前面，0 表示不应排在前面
 */
int comesBefore(const Book *x, const Book *y)
{
    if (x->count != y->count)
    {
        return x->count > y->count;          /* 借阅次数多的在前 */
    }
    return strcmp(x->isbn, y->isbn) < 0;     /* 次数相同，ISBN 小的在前 */
}

int main(void)
{
    int n, k, i, j;
    Book tmp;

    /* 1. 读入 n 和 k */
    if (scanf("%d %d", &n, &k) != 2)
    {
        return 0;
    }

    /* 2. 依次读入每本图书的 ISBN、书名、借阅次数 */
    for (i = 0; i < n; i++)
    {
        if (scanf("%s %s %d", a[i].isbn, a[i].title, &a[i].count) != 3)
        {
            return 0;
        }
    }

    /* 3. 冒泡排序：相邻两本比较，需要交换就交换 */
    for (i = 0; i < n - 1; i++)
    {
        int swapped = 0;   /* 本轮是否发生过交换 */
        for (j = 0; j < n - 1 - i; j++)
        {
            if (comesBefore(&a[j + 1], &a[j]))
            {
                tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (swapped == 0)
        {
            break;         /* 本轮没有交换，说明已经有序，提前结束 */
        }
    }

    /* 4. 输出前 k 名 */
    for (i = 0; i < k; i++)
    {
        printf("%d %s %s %d\n", i + 1, a[i].isbn, a[i].title, a[i].count);
    }
    return 0;
}
