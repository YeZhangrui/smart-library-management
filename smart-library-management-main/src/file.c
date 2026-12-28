/*
 * 文件名 ：file.c
 * 功  能 ：文件模块：程序启动时加载数据、退出时保存数据
 * 负责人 ：组长（已完成并测试，各模块直接调用 loadAll / saveAll 即可）
 *
 * 文件格式说明（三个文件都用二进制方式读写）：
 *   books.dat   ：先写 1 个 int（图书种数 bookCount），紧接着写 bookCount 个 Book 结构体
 *   readers.dat ：先写 1 个 int（读者人数 readerCount），紧接着写 readerCount 个 Reader 结构体
 *   records.dat ：先写 1 个 int（记录条数 recordCount），紧接着写 recordCount 个 BorrowRecord 结构体
 *
 * 为什么二进制读写适合本系统：
 *   1. 一次 fwrite / fread 就能把整个结构体数组存下来、读回来，代码简单；
 *   2. 结构体里既有整数、浮点数，又有字符串，二进制方式不用考虑分隔符问题。
 * 注意：结构体定义一旦改动（增删字段），旧的 .dat 文件就不能用了，删掉重新添加数据即可。
 */
#include "common.h"

/*
 * 函数名：loadBooks
 * 功  能：从 books.dat 读取全部图书到全局数组 books（内部函数）。
 * 参  数：无
 * 返回值：成功读到数据返回 1；文件不存在或数据损坏返回 0
 * 说  明：读取时先读数量 n，检查 n 是否在 0~MAX_BOOKS 之间，
 *         再读取 n 个结构体；最坏情况也只会写入数组容量范围内，不会越界。
 */
static int loadBooks(void)
{
    FILE *fp = fopen(BOOK_FILE, "rb");
    int n;

    if (fp == NULL)
    {
        return 0;   /* 文件不存在：首次运行，当作空书库 */
    }
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_BOOKS)
    {
        printf("警告：%s 文件格式不正确，已忽略。\n", BOOK_FILE);
        fclose(fp);
        return 0;
    }
    if (n > 0 && fread(books, sizeof(Book), (size_t)n, fp) != (size_t)n)
    {
        printf("警告：%s 数据不完整，已忽略。\n", BOOK_FILE);
        fclose(fp);
        return 0;
    }
    bookCount = n;
    fclose(fp);
    return 1;
}

/*
 * 函数名：loadReaders
 * 功  能：从 readers.dat 读取全部读者到全局数组 readers（内部函数）。
 * 参  数：无
 * 返回值：成功返回 1；文件不存在或数据损坏返回 0
 */
static int loadReaders(void)
{
    FILE *fp = fopen(READER_FILE, "rb");
    int n;

    if (fp == NULL)
    {
        return 0;
    }
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_READERS)
    {
        printf("警告：%s 文件格式不正确，已忽略。\n", READER_FILE);
        fclose(fp);
        return 0;
    }
    if (n > 0 && fread(readers, sizeof(Reader), (size_t)n, fp) != (size_t)n)
    {
        printf("警告：%s 数据不完整，已忽略。\n", READER_FILE);
        fclose(fp);
        return 0;
    }
    readerCount = n;
    fclose(fp);
    return 1;
}

/*
 * 函数名：loadRecords
 * 功  能：从 records.dat 读取全部借阅记录到全局数组 records（内部函数）。
 * 参  数：无
 * 返回值：成功返回 1；文件不存在或数据损坏返回 0
 */
static int loadRecords(void)
{
    FILE *fp = fopen(RECORD_FILE, "rb");
    int n;

    if (fp == NULL)
    {
        return 0;
    }
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_RECORDS)
    {
        printf("警告：%s 文件格式不正确，已忽略。\n", RECORD_FILE);
        fclose(fp);
        return 0;
    }
    if (n > 0 && fread(records, sizeof(BorrowRecord), (size_t)n, fp) != (size_t)n)
    {
        printf("警告：%s 数据不完整，已忽略。\n", RECORD_FILE);
        fclose(fp);
        return 0;
    }
    recordCount = n;
    fclose(fp);
    return 1;
}

/*
 * 函数名：loadAll
 * 功  能：依次加载三个数据文件（程序启动时调用一次）。
 * 参  数：无
 * 返回值：成功读取到的文件个数（0~3）。
 *         文件不存在不算错误——首次运行本来就没有数据文件。
 */
int loadAll(void)
{
    int loaded = 0;

    loaded += loadBooks();
    loaded += loadReaders();
    loaded += loadRecords();
    return loaded;
}

/*
 * 函数名：saveBooks
 * 功  能：把全部图书写入 books.dat（内部函数）。
 * 参  数：无
 * 返回值：成功返回 1，失败（如没有写权限）返回 0
 * 说  明：“wb” 方式打开会新建或清空原文件，所以每次都是完整覆盖保存。
 */
static int saveBooks(void)
{
    FILE *fp = fopen(BOOK_FILE, "wb");

    if (fp == NULL)
    {
        return 0;
    }
    fwrite(&bookCount, sizeof(int), 1, fp);
    if (bookCount > 0)
    {
        fwrite(books, sizeof(Book), (size_t)bookCount, fp);
    }
    if (fclose(fp) != 0)
    {
        return 0;
    }
    return 1;
}

/*
 * 函数名：saveReaders
 * 功  能：把全部读者写入 readers.dat（内部函数）。
 * 参  数：无
 * 返回值：成功返回 1，失败返回 0
 */
static int saveReaders(void)
{
    FILE *fp = fopen(READER_FILE, "wb");

    if (fp == NULL)
    {
        return 0;
    }
    fwrite(&readerCount, sizeof(int), 1, fp);
    if (readerCount > 0)
    {
        fwrite(readers, sizeof(Reader), (size_t)readerCount, fp);
    }
    if (fclose(fp) != 0)
    {
        return 0;
    }
    return 1;
}

/*
 * 函数名：saveRecords
 * 功  能：把全部借阅记录写入 records.dat（内部函数）。
 * 参  数：无
 * 返回值：成功返回 1，失败返回 0
 */
static int saveRecords(void)
{
    FILE *fp = fopen(RECORD_FILE, "wb");

    if (fp == NULL)
    {
        return 0;
    }
    fwrite(&recordCount, sizeof(int), 1, fp);
    if (recordCount > 0)
    {
        fwrite(records, sizeof(BorrowRecord), (size_t)recordCount, fp);
    }
    if (fclose(fp) != 0)
    {
        return 0;
    }
    return 1;
}

/*
 * 函数名：saveAll
 * 功  能：依次保存三个数据文件（退出程序前调用一次）。
 * 参  数：无
 * 返回值：三个文件全部保存成功返回 1，只要有任意一个失败就返回 0
 * 说  明：用 ok 变量记录结果，不因为前一个失败就跳过后面两个文件的保存。
 */
int saveAll(void)
{
    int ok = 1;

    if (!saveBooks())
    {
        ok = 0;
    }
    if (!saveReaders())
    {
        ok = 0;
    }
    if (!saveRecords())
    {
        ok = 0;
    }
    return ok;
}
