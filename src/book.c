/*
 * 文件名 ：book.c
 * 功  能 ：图书管理模块：图书的添加、删除、按 ISBN 查询、显示全部，
 *          并用一棵二叉搜索树（ISBN 索引树）加速按 ISBN 查询。
 * 负责人 ：开发A（组长）
 * 包含函数：bookMenu / printBook / findBookByIsbn / addBook / deleteBook / listAllBooks /
 *           rebuildBookIndex / showBookIndex
 * 完成标准：子菜单每一项都能正确运行；对非法输入（空 ISBN、重复 ISBN、馆藏数为负等）
 *           给出清楚的提示，程序不崩溃、数组不越界；索引树与 books 数组始终保持一致。
 * 状  态 ：开发A 已实现全部业务函数（2026-12-28），同日增加 ISBN 二叉搜索树索引
 *
 * 索引树说明（为什么需要它）：
 *   原来按 ISBN 查找要从头到尾比较每一本书，时间复杂度 O(n)；
 *   把 ISBN 按“二叉搜索树”组织后，查找时从根节点开始比较，
 *   小于当前节点就走左边，大于就走右边，平均只需比较约 log2(n) 次（O(log n)）。
 *   本模块用“结构体数组 + 下标当指针”的方式实现这棵树，不使用 malloc，
 *   好处是：不需要动态分配和释放内存，重建时只要把计数清零即可，不会有内存泄漏。
 */
#include "common.h"

/* ================================================================
 * 一、ISBN 索引树（二叉搜索树）
 * ================================================================ */

/*
 * 索引树节点
 *   isbn      —— 关键字：图书 ISBN（按字典序比较大小）
 *   bookIndex —— 这本书在 books 数组中的下标
 *   left      —— 左子树在 indexNodes 数组中的下标，-1 表示没有左子树
 *   right     —— 右子树下标，-1 表示没有右子树
 */
typedef struct
{
    char isbn[20];
    int  bookIndex;
    int  left;
    int  right;
} IndexNode;

static IndexNode indexNodes[MAX_BOOKS];   /* 索引树的全部节点（最多一本图书一个节点） */
static int indexNodeCount = 0;            /* 当前节点个数 */
static int indexRoot = -1;                /* 根节点下标，-1 表示空树 */

/*
 * 函数名：insertIndexNode
 * 功  能 ：把一本书的 ISBN 递归插入以 node 为根的子树，返回插入后这棵子树的根下标。
 * 参  数 ：node —— 当前子树根节点下标（-1 表示空子树）；isbn —— 图书 ISBN；
 *          bookIndex —— 图书在 books 数组中的下标
 * 返回值 ：插入后该子树的根节点下标
 * 思  路 ：① 如果 node == -1，说明走到空位置了，新建一个节点并返回它的下标；
 *          ② 否则用 strcmp 比较：isbn 更小就递归插入左子树，更大就插入右子树；
 *          ③ ISBN 相同（理论上不会出现，因为添加图书时已查重）就不再插入。
 */
static int insertIndexNode(int node, const char *isbn, int bookIndex)
{
    int cmp;

    if (node == -1)
    {
        /* 走到空位置：新建节点（数组容量与 books 相同，不会越界） */
        strcpy(indexNodes[indexNodeCount].isbn, isbn);
        indexNodes[indexNodeCount].bookIndex = bookIndex;
        indexNodes[indexNodeCount].left = -1;
        indexNodes[indexNodeCount].right = -1;
        return indexNodeCount++;
    }

    cmp = strcmp(isbn, indexNodes[node].isbn);
    if (cmp == 0)
    {
        return node;      /* 已存在，不重复插入 */
    }
    if (cmp < 0)
    {
        indexNodes[node].left = insertIndexNode(indexNodes[node].left, isbn, bookIndex);
    }
    else
    {
        indexNodes[node].right = insertIndexNode(indexNodes[node].right, isbn, bookIndex);
    }
    return node;
}

/*
 * 函数名：searchIndexNode
 * 功  能 ：在索引树中查找指定 ISBN 所在的节点（内部函数）。
 * 参  数 ：isbn —— 要查找的 ISBN
 * 返回值 ：找到返回节点下标，找不到返回 -1
 * 思  路 ：从根节点开始循环比较：相等就找到；更小就走左子树，更大就走右子树；
 *          走到 -1 说明树里没有这本书。
 */
static int searchIndexNode(const char *isbn)
{
    int node = indexRoot;

    while (node != -1)
    {
        int cmp = strcmp(isbn, indexNodes[node].isbn);

        if (cmp == 0)
        {
            return node;
        }
        node = (cmp < 0) ? indexNodes[node].left : indexNodes[node].right;
    }
    return -1;
}

/*
 * 函数名：indexHeight
 * 功  能 ：计算以 node 为根的子树的高度（内部函数）。
 * 参  数 ：node —— 子树根节点下标
 * 返回值 ：子树高度；空树（node == -1）返回 0
 * 思  路 ：高度 = 左右子树高度中较大的那个 + 1。
 */
static int indexHeight(int node)
{
    int leftHeight;
    int rightHeight;

    if (node == -1)
    {
        return 0;
    }
    leftHeight = indexHeight(indexNodes[node].left);
    rightHeight = indexHeight(indexNodes[node].right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

/*
 * 函数名：printIndexInOrder
 * 功  能 ：中序遍历索引树并逐个打印节点（内部函数）。
 * 参  数 ：node —— 子树根节点下标
 * 返回值 ：无
 * 思  路 ：先左子树、再当前节点、最后右子树。二叉搜索树的中序遍历结果一定是升序的，
 *          所以打印出来的 ISBN 是从小到大排列的。
 */
static void printIndexInOrder(int node)
{
    if (node == -1)
    {
        return;
    }
    printIndexInOrder(indexNodes[node].left);
    printf("  %s -> books[%d] 《%s》\n",
           indexNodes[node].isbn, indexNodes[node].bookIndex,
           books[indexNodes[node].bookIndex].title);
    printIndexInOrder(indexNodes[node].right);
}

/*
 * 函数名：rebuildBookIndex
 * 功  能 ：根据当前 books 数组重新建立整棵索引树。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：先把节点计数和根节点清零（相当于清空旧树），再把每本图书依次插入。
 *          什么时候需要重建：① 程序启动加载数据之后；② 删除图书之后——因为删除时
 *          后面的图书会往前挪，数组下标发生变化，索引树里记录的下标就不准了，
 *          直接重建最简单可靠。
 */
void rebuildBookIndex(void)
{
    int i;

    indexNodeCount = 0;
    indexRoot = -1;
    for (i = 0; i < bookCount; i++)
    {
        indexRoot = insertIndexNode(indexRoot, books[i].isbn, i);
    }
}

/*
 * 函数名：showBookIndex
 * 功  能 ：显示索引树的内容：按 ISBN 升序（中序遍历）输出每个节点，
 *          并显示节点个数和树高，方便在演示时说明“查找为什么变快了”。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 */
void showBookIndex(void)
{
    if (indexNodeCount == 0)
    {
        printf("索引树为空（书库中还没有图书）。\n");
        return;
    }

    printf("======== ISBN 索引树（中序遍历，ISBN 升序）========\n");
    printIndexInOrder(indexRoot);
    printf("节点数：%d，树高：%d\n", indexNodeCount, indexHeight(indexRoot));
    printf("查找时从根节点开始比较，平均只需比较约 log2(n) 次。\n");
    printf("====================================================\n");
}

/* ================================================================
 * 二、图书管理子菜单与各功能函数
 * ================================================================ */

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
        printf("  5. 显示 ISBN 索引树\n");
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
            case 5:
                showBookIndex();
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
 * 功  能 ：按统一格式打印一本图书的信息（一行显示，便于列表和查询结果复用）。
 * 参  数 ：b —— 指向要打印的图书（例如 &books[0]）
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：直接用 printf 按固定顺序输出 ISBN、书名、作者、分类、馆藏、可借、累计借阅次数。
 *          全模块只在这里定义输出格式，保证显示风格统一。
 */
void printBook(const Book *b)
{
    printf("ISBN %s | 《%s》 | 作者 %s | 分类 %s | 馆藏 %d 本 | 可借 %d 本 | 累计借阅 %d 次\n",
           b->isbn, b->title, b->author, b->category, b->total, b->available, b->borrowCount);
}

/*
 * 函数名：findBookByIsbn
 * 功  能 ：按 ISBN 精确查找图书（借助索引树，O(log n)）。
 * 参  数 ：isbn —— 要查找的 ISBN 字符串
 * 返回值 ：找到返回该图书在 books 数组中的下标（0 ~ bookCount-1）；找不到返回 -1
 * 负责人 ：开发A
 * 思  路 ：在索引树里找到节点，再取出节点里记录的 books 下标。
 *          如果发现索引树的节点数与 bookCount 不一致（例如刚加载数据还没建树），
 *          先自动重建一次，保证任何调用顺序下结果都正确。
 * 说  明 ：借阅模块、统计与排行模块也会调用本函数，返回值约定不能改。
 */
int findBookByIsbn(const char *isbn)
{
    int node;

    if (indexNodeCount != bookCount)
    {
        rebuildBookIndex();      /* 索引与数组不同步：先重建 */
    }

    node = searchIndexNode(isbn);
    if (node == -1)
    {
        return -1;
    }
    return indexNodes[node].bookIndex;
}

/*
 * 函数名：addBook
 * 功  能 ：录入一本新图书：从键盘输入 ISBN、书名、作者、分类、馆藏册数，
 *          保存到 books 数组末尾并插入索引树；新书可借数量 = 馆藏册数，借阅次数 = 0。
 * 参  数 ：无（信息在函数内从键盘输入）
 * 返回值 ：1 添加成功；0 添加失败（书库已满 / ISBN 为空或重复 / 书名为空 / 馆藏册数不合法）
 * 负责人 ：开发A
 * 思  路 ：① 先检查书库是否已满；② 读入 ISBN，检查不能为空、不能和已有图书重复
 *          （重复检查直接调用 findBookByIsbn，正好用上索引树）；
 *          ③ 读入书名（不能为空）、作者、分类；④ 读入馆藏册数，必须大于 0；
 *          ⑤ 全部通过才把数据写入 books[bookCount]，bookCount++，并把新书插入索引树。
 * 说  明 ：ISBN、书名等先用局部数组接收，校验通过后再拷贝进结构体，
 *          这样校验失败时不会在数组里留下“半本书”。
 */
int addBook(void)
{
    char isbn[20];
    char title[60];
    char author[40];
    char category[20];
    int total;
    Book *b;                    /* 指向新图书在数组中的位置 */

    if (bookCount >= MAX_BOOKS)
    {
        printf("书库已满（最多 %d 种），添加失败。\n", MAX_BOOKS);
        return 0;
    }

    inputLine("请输入 ISBN：", isbn, sizeof(isbn));
    if (strlen(isbn) == 0)
    {
        printf("ISBN 不能为空，添加失败。\n");
        return 0;
    }
    if (findBookByIsbn(isbn) != -1)
    {
        printf("ISBN %s 已存在，不能重复添加。\n", isbn);
        return 0;
    }

    inputLine("请输入书名：", title, sizeof(title));
    if (strlen(title) == 0)
    {
        printf("书名不能为空，添加失败。\n");
        return 0;
    }
    inputLine("请输入作者：", author, sizeof(author));
    inputLine("请输入分类（例如：计算机）：", category, sizeof(category));

    total = inputInt("请输入馆藏册数：");
    if (total <= 0)
    {
        printf("馆藏册数必须大于 0，添加失败。\n");
        return 0;
    }

    /* 校验全部通过：把数据存入数组末尾（两个数组长度相同，strcpy 不会越界） */
    b = &books[bookCount];
    strcpy(b->isbn, isbn);
    strcpy(b->title, title);
    strcpy(b->author, author);
    strcpy(b->category, category);
    b->total = total;
    b->available = total;       /* 新书全部在馆可借 */
    b->borrowCount = 0;         /* 还没被借过 */
    bookCount++;

    /* 同步维护索引树：新书下标就是 bookCount-1 */
    indexRoot = insertIndexNode(indexRoot, b->isbn, bookCount - 1);

    printf("添加成功：《%s》（ISBN %s），馆藏 %d 本。\n", b->title, b->isbn, b->total);
    return 1;
}

/*
 * 函数名：deleteBook
 * 功  能 ：按 ISBN 删除一本图书。
 * 参  数 ：无（ISBN 在函数内从键盘输入）
 * 返回值 ：1 删除成功；0 删除失败（ISBN 为空 / 图书不存在 / 该书还有书在外未还）
 * 负责人 ：开发A
 * 思  路 ：① 读入 ISBN 并查找；② 如果 available < total，说明还有书被借出未还，
 *          不允许删除（历史借阅记录继续保留）；③ 否则把下标 idx 之后的图书依次
 *          往前挪一位，再把 bookCount 减 1；④ 图书挪动后下标变了，所以重建索引树。
 */
int deleteBook(void)
{
    char isbn[20];
    int idx;
    int i;

    inputLine("请输入要删除的图书 ISBN：", isbn, sizeof(isbn));
    if (strlen(isbn) == 0)
    {
        printf("ISBN 不能为空，删除失败。\n");
        return 0;
    }

    idx = findBookByIsbn(isbn);
    if (idx == -1)
    {
        printf("未找到 ISBN 为 %s 的图书，删除失败。\n", isbn);
        return 0;
    }
    if (books[idx].available < books[idx].total)
    {
        printf("《%s》还有 %d 本被借出未还，不能删除。\n",
               books[idx].title, books[idx].total - books[idx].available);
        return 0;
    }

    printf("已删除图书《%s》（ISBN %s）。\n", books[idx].title, isbn);

    /* 后面的图书依次前移，填补被删除的位置 */
    for (i = idx; i < bookCount - 1; i++)
    {
        books[i] = books[i + 1];
    }
    bookCount--;

    /* 图书下标发生变化，索引树里记录的下标不再准确：直接重建 */
    rebuildBookIndex();
    return 1;
}

/*
 * 函数名：listAllBooks
 * 功  能 ：显示书库中的全部图书（没有图书时提示“书库为空”）。
 * 参  数 ：无
 * 返回值 ：无
 * 负责人 ：开发A
 * 思  路 ：先判断 bookCount 是否为 0；不为 0 时打印表头，再循环调用 printBook
 *          逐本输出，最后打印总种数。显示顺序是录入顺序（数组顺序），
 *          想看 ISBN 升序请用“显示 ISBN 索引树”。
 */
void listAllBooks(void)
{
    int i;

    if (bookCount == 0)
    {
        printf("当前书库为空。\n");
        return;
    }

    printf("================ 全部图书（共 %d 种） ================\n", bookCount);
    for (i = 0; i < bookCount; i++)
    {
        printf("[%d] ", i + 1);
        printBook(&books[i]);
    }
    printf("======================================================\n");
}
