#include <stdio.h>
/* P5: one counter for each of the 24 hours. */
int main(void)
{
    int cnt[24]={0},n,i,h,max=0,first=1;
    if (scanf("%d",&n)!=1 || n<1 || n>100000) return 0;
    for (i=0;i<n;i++) {
        if (scanf("%d",&h)!=1 || h<0 || h>23) return 0;
        cnt[h]++;
    }
    for (i=0;i<24;i++) {
        printf("%s%d",i?" ":"",cnt[i]);
        if (cnt[i]>max) max=cnt[i];
    }
    puts("");
    for (i=0;i<24;i++) if (cnt[i]==max) {
        printf("%s%d",first?"":" ",i); first=0;
    }
    puts("");
    return 0;
}
