/*
 * 文件名 ：util.c
 * 功  能 ：通用工具模块：控制台初始化、键盘输入、暂停、日期计算
 * 负责人 ：组长（已完成并测试，各模块直接调用即可，不要重复编写）
 * 说  明 ：如果发现本文件有 bug，请反馈给组长统一修改。
 */
#include "common.h"

#ifdef _WIN32
#include <windows.h>   /* SetConsoleCP / SetConsoleOutputCP / SetConsoleTextAttribute */
#include <conio.h>     /* _getch，用于密码 * 号掩码输入 */
#include <io.h>        /* _isatty / _fileno，用于判断标准输入是否为交互终端 */

/* 保存程序启动时控制台原本的配色属性，供 resetTextColor 恢复 */
static WORD defaultConsoleAttr = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
#endif

/*
 * 函数名：initConsole
 * 功  能：Windows 下把控制台代码页设置为 UTF-8（65001），防止中文显示乱码，
 *         并记录控制台初始配色属性；其他操作系统什么也不做。
 * 参  数：无
 * 返回值：无
 */
void initConsole(void)
{
#ifdef _WIN32
    HANDLE hOut;
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    /* 把控制台的输入、输出代码页都设为 UTF-8（65001），
       这样中文输入和中文显示才能保持一致 */
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    /* 记录控制台默认的前景/背景色，便于后面设置颜色后恢复原样 */
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi))
    {
        defaultConsoleAttr = csbi.wAttributes;
    }
#endif
}

/*
 * 函数名：setTextColor
 * 功  能：设置 Windows 控制台文字颜色（保留原背景色，只改前景色）。
 * 参  数：color —— 颜色编号（COLOR_DEFAULT / COLOR_GREEN / COLOR_YELLOW / COLOR_RED / COLOR_CYAN）
 * 返回值：无
 * 说  明：使用 Windows API（SetConsoleTextAttribute），不依赖第三方库；
 *         若输出被重定向到文件，该调用不会向文件写入乱码控制符。
 */
void setTextColor(int color)
{
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    WORD bg = (WORD)(defaultConsoleAttr & 0xF0);
    WORD attr = defaultConsoleAttr;

    if (hOut == INVALID_HANDLE_VALUE)
    {
        return;
    }

    switch (color)
    {
        case COLOR_GREEN:
            attr = (WORD)(bg | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            break;
        case COLOR_YELLOW:
            attr = (WORD)(bg | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            break;
        case COLOR_RED:
            attr = (WORD)(bg | FOREGROUND_RED | FOREGROUND_INTENSITY);
            break;
        case COLOR_CYAN:
            attr = (WORD)(bg | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
            break;
        case COLOR_DEFAULT:
        default:
            attr = defaultConsoleAttr;
            break;
    }
    SetConsoleTextAttribute(hOut, attr);
#else
    (void)color;
#endif
}

/*
 * 函数名：resetTextColor
 * 功  能：将控制台文字颜色恢复为启动时的默认配色。
 * 参  数：无
 * 返回值：无
 */
void resetTextColor(void)
{
    setTextColor(COLOR_DEFAULT);
}

/*
 * 函数名：inputLine
 * 功  能：先输出提示语，再从键盘读入一行字符串（可以包含空格），自动去掉行尾回车。
 * 参  数：prompt —— 提示语（不需要提示时可传 "" 或 NULL）
 *         buf    —— 保存输入结果的字符数组
 *         size   —— 数组 buf 的总长度（最多保存 size-1 个字符 + 结束符 '\0'）
 * 返回值：无
 * 说  明：① fgets 会把回车 '\n' 一起读进来，用 strcspn 找到 '\r' 或 '\n' 并改成 '\0'；
 *         ② 如果一行输入超过 buf 的容量（没读到换行符），把本行剩余字符读掉丢弃，
 *            避免残留内容干扰下一次输入。
 */
void inputLine(const char *prompt, char *buf, int size)
{
    int ch;

    if (prompt != NULL)
    {
        printf("%s", prompt);
    }
    if (fgets(buf, size, stdin) == NULL)
    {
        /* 读到文件结尾或出错：返回空字符串 */
        buf[0] = '\0';
        return;
    }
    if (strchr(buf, '\n') == NULL && strchr(buf, '\r') == NULL)
    {
        /* 本行太长，缓冲区没装下换行符：循环读取并丢弃本行剩余字符 */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* 空循环体，只起到“丢弃”作用 */
        }
    }
    /* strcspn 返回第一个 '\r' 或 '\n' 的位置，把它改成字符串结束符 */
    buf[strcspn(buf, "\r\n")] = '\0';
}

/*
 * 函数名：inputPassword
 * 功  能：输出提示语并读入密码；在 Windows 交互控制台下逐字符读取并显示 '*'，
 *         支持退格键删除，避免明文密码直接暴露在屏幕上。
 * 参  数：prompt —— 提示语
 *         buf    —— 保存密码结果的字符数组
 *         size   —— 数组 buf 的总长度
 * 返回值：无
 * 说  明：如果程序是在做重定向测试（如 lms.exe < test.txt，stdin 不是交互终端），
 *         自动退回 inputLine 读取，保证自动化测试脚本仍能正常跑通。
 */
void inputPassword(const char *prompt, char *buf, int size)
{
#ifdef _WIN32
    int len = 0;
    int ch;

    if (size <= 0)
    {
        return;
    }
    if (!_isatty(_fileno(stdin)))
    {
        /* 非交互终端（例如输入重定向测试）：直接按普通行读取 */
        inputLine(prompt, buf, size);
        return;
    }

    if (prompt != NULL)
    {
        printf("%s", prompt);
        fflush(stdout);
    }

    for (;;)
    {
        ch = _getch();
        if (ch == 0 || ch == 0xE0)
        {
            /* 方向键、功能键会产生两个字节的扫描码，再读掉第二个字节即可忽略 */
            (void)_getch();
            continue;
        }
        if (ch == '\r' || ch == '\n')
        {
            putchar('\n');
            break;
        }
        if (ch == '\b' || ch == 127)
        {
            /* 退格键：如果已输入字符，就把光标回退一格并用空格擦掉 '*' */
            if (len > 0)
            {
                len--;
                printf("\b \b");
                fflush(stdout);
            }
            continue;
        }
        if (ch == 3)
        {
            /* Ctrl+C：取消当前输入并返回空串 */
            putchar('\n');
            len = 0;
            break;
        }
        if (ch >= 32 && ch <= 126 && len < size - 1)
        {
            buf[len++] = (char)ch;
            putchar('*');
            fflush(stdout);
        }
    }
    buf[len] = '\0';
#else
    inputLine(prompt, buf, size);
#endif
}

/*
 * 函数名：inputInt
 * 功  能：输出提示语并读入一个整数；如果输入的不是合法整数，会一直提示重新输入。
 * 参  数：prompt —— 提示语
 * 返回值：用户输入的整数
 * 说  明：先用 inputLine 读入一整行，再用 sscanf 尝试按整数解析，
 *         这样不会出现 scanf("%d") 把回车留在缓冲区里的小毛病。
 */
int inputInt(const char *prompt)
{
    char buf[64];
    int value;

    for (;;)
    {
        inputLine(prompt, buf, sizeof(buf));
        if (sscanf(buf, "%d", &value) == 1)
        {
            return value;
        }
        printf("输入格式有误，请输入一个整数！\n");
    }
}

/*
 * 函数名：pauseScreen
 * 功  能：暂停程序，提示用户按回车键后继续（方便看清上一步的输出结果）。
 * 参  数：无
 * 返回值：无
 */
void pauseScreen(void)
{
    char dummy[8];
    inputLine("按回车键继续...", dummy, sizeof(dummy));
}

/*
 * 函数名：isLeapYear
 * 功  能：判断某一年是不是闰年（内部使用的辅助函数）。
 * 参  数：year —— 年份，例如 2026
 * 返回值：是闰年返回 1，否则返回 0
 * 说  明：闰年规则：能被 4 整除但不能被 100 整除，或者能被 400 整除。
 */
static int isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

/*
 * 函数名：daysInMonth
 * 功  能：返回某年某月一共有多少天（内部使用的辅助函数）。
 * 参  数：year —— 年份；month —— 月份（1~12）
 * 返回值：该月的天数
 * 说  明：用静态数组保存每个月的天数，2 月遇到闰年时返回 29。
 */
static int daysInMonth(int year, int month)
{
    static const int mdays[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    if (month == 2 && isLeapYear(year))
    {
        return 29;
    }
    return mdays[month];
}

/*
 * 函数名：getToday
 * 功  能：获取系统当前日期，并转换成 yyyymmdd 形式的整数。
 * 参  数：无
 * 返回值：今天的日期，例如 2026 年 12 月 28 日返回 20261228
 * 说  明：time(NULL) 得到当前时间戳，localtime 把它拆成年、月、日。
 */
int getToday(void)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    return (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
}

/*
 * 函数名：dateToDays
 * 功  能：把日期换算成“从公元 1 年 1 月 1 日开始数的天数”（内部辅助函数）。
 * 参  数：date —— yyyymmdd 形式的日期
 * 返回值：对应的天数（整数）
 * 说  明：思路：把之前每一年、每一个整月的天数累加起来，再加上当月的日号。
 *         这是“计算两个日期相差几天”的关键一步。
 */
static int dateToDays(int date)
{
    int y = date / 10000;
    int m = date / 100 % 100;
    int d = date % 100;
    int i;
    int days = 0;

    for (i = 1; i < y; i++)
    {
        days += isLeapYear(i) ? 366 : 365;   /* 整年的天数 */
    }
    for (i = 1; i < m; i++)
    {
        days += daysInMonth(y, i);           /* 整月的天数 */
    }
    return days + d;
}

/*
 * 函数名：daysBetween
 * 功  能：计算两个日期之间相隔多少天。
 * 参  数：date1 —— 起止日期中较早的日期；date2 —— 较晚的日期
 * 返回值：date2 比 date1 晚多少天（date2 == date1 返回 0；date2 早于 date1 返回负数）
 * 说  明：先把两个日期都换算成“总天数”，再相减即可，不用考虑大小月和闰年。
 * 示例：daysBetween(20261228, 20270102) 返回 5
 */
int daysBetween(int date1, int date2)
{
    return dateToDays(date2) - dateToDays(date1);
}

/*
 * 函数名：addDays
 * 功  能：计算某个日期往后推若干天后的日期。
 * 参  数：date —— 起始日期（yyyymmdd）；days —— 往后推的天数（要求 days >= 0）
 * 返回值：新的日期（yyyymmdd）
 * 说  明：每推一天就把“日”加 1：如果日超过了当月最大天数，就进位到下个月 1 日；
 *         如果月份超过 12，就进位到下一年 1 月。
 * 示例：addDays(20261228, 30) 返回 20270127
 */
int addDays(int date, int days)
{
    int y = date / 10000;
    int m = date / 100 % 100;
    int d = date % 100;

    while (days > 0)
    {
        d++;
        if (d > daysInMonth(y, m))
        {
            d = 1;
            m++;
            if (m > 12)
            {
                m = 1;
                y++;
            }
        }
        days--;
    }
    return y * 10000 + m * 100 + d;
}
