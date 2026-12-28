/*
 * 文件名 ：bst_solution.c
 * 功  能 ：OJ 题目《林老师的 ISBN 索引树》参考代码（C 语言，大一水平）
 * 思  路 ：用三个数组保存二叉搜索树的节点（ISBN、左孩子、右孩子），
 *          插入时从根往下走并记录每个节点的深度，查找时统计比较次数。
 * 作  者 ：第 ____ 组
 */
#include <stdio.h>
#include <string.h>

#define MAXN 1000        /* 最多插入的图书数量 */

char isbn[MAXN + 5][24];   /* 每个节点的 ISBN */
int  leftChild[MAXN + 5];  /* 左孩子下标，-1 表示没有 */
int  rightChild[MAXN + 5]; /* 右孩子下标，-1 表示没有 */
int  depth[MAXN + 5];      /* 节点深度，根为 1 */

int main(void)
{
    int n, m;
    int i, j;
    int root = -1;          /* 根节点下标，-1 表示空树 */
    int maxDepth = 0;       /* 树高 = 所有节点深度的最大值 */

    /* 1. 读入 n 本书，按输入顺序依次插入二叉搜索树 */
    if (scanf("%d", &n) != 1)
    {
        return 0;
    }
    for (i = 0; i < n; i++)
    {
        int cur;

        if (scanf("%s", isbn[i]) != 1)
        {
            return 0;
        }
        leftChild[i] = -1;
        rightChild[i] = -1;

        if (root == -1)
        {
            /* 第一本书成为根节点 */
            root = i;
            depth[i] = 1;
        }
        else
        {
            /* 从根开始往下找空位置 */
            cur = root;
            for (;;)
            {
                if (strcmp(isbn[i], isbn[cur]) < 0)
                {
                    if (leftChild[cur] == -1)
                    {
                        leftChild[cur] = i;
                        depth[i] = depth[cur] + 1;
                        break;
                    }
                    cur = leftChild[cur];
                }
                else
                {
                    if (rightChild[cur] == -1)
                    {
                        rightChild[cur] = i;
                        depth[i] = depth[cur] + 1;
                        break;
                    }
                    cur = rightChild[cur];
                }
            }
        }

        if (depth[i] > maxDepth)
        {
            maxDepth = depth[i];
        }
    }

    /* 2. 依次回答 m 个查询 */
    if (scanf("%d", &m) != 1)
    {
        return 0;
    }
    for (j = 0; j < m; j++)
    {
        char query[24];
        int cur = root;
        int steps = 0;       /* 比较次数 = 找到时的深度 */
        int answer = -1;

        if (scanf("%s", query) != 1)
        {
            return 0;
        }
        while (cur != -1)
        {
            int cmp;

            steps++;
            cmp = strcmp(query, isbn[cur]);
            if (cmp == 0)
            {
                answer = steps;
                break;
            }
            cur = (cmp < 0) ? leftChild[cur] : rightChild[cur];
        }
        printf("%d\n", answer);
    }

    /* 3. 输出树高 */
    printf("%d\n", maxDepth);
    return 0;
}
