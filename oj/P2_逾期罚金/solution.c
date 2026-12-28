#include <stdio.h>
/* P2: Gregorian calendar; keep all money in integer cents. */
static int leap(int y) { return y%400==0 || (y%4==0 && y%100!=0); }
static int serial(int d)
{
    static const int monthDays[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    int y=d/10000,m=d/100%100,day=d%100,i,prev=y-1;
    int sum=365*prev+prev/4-prev/100+prev/400+day;
    for (i=1;i<m;i++) sum+=monthDays[i-1]+(i==2 && leap(y));
    return sum;
}
int main(void)
{
    int n,i,due,actual,days;
    int cents,total=0;
    char title[201];
    if (scanf("%d",&n)!=1 || n<1 || n>100) return 0;
    for (i=0;i<n;i++) {
        if (scanf("%200s%d%d",title,&due,&actual)!=3) return 0;
        days=serial(actual)-serial(due);
        if (days<0) days=0;
        cents=20*days; total+=cents;
        printf("%s %d %d.%02d\n",title,days,cents/100,cents%100);
    }
    /* UTF-8 bytes for the Chinese output label; source is ASCII. */
    printf("\xE5\x90\x88\xE8\xAE\xA1 %d.%02d\n",total/100,total%100);
    return 0;
}
