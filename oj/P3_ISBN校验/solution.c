#include <stdio.h>
#include <string.h>
/* P3: validate length, digits and ISBN-13 check digit. */
static int valid(const char *s)
{
    int i,sum=0,weight;
    if (strlen(s)!=13) return 0;
    for (i=0;i<13;i++) if (s[i]<'0' || s[i]>'9') return 0;
    for (i=0;i<12;i++) {
        weight=i%2?3:1;
        sum+=(s[i]-'0')*weight;
    }
    return (10-sum%10)%10==s[12]-'0';
}
int main(void)
{
    int n,i;
    char s[121];
    if (scanf("%d",&n)!=1 || n<1 || n>100) return 0;
    for (i=0;i<n;i++) {
        if (scanf("%120s",s)!=1) return 0;
        /* Correct / incorrect, encoded as UTF-8. */
        puts(valid(s)?"\xE6\xAD\xA3\xE7\xA1\xAE":"\xE9\x94\x99\xE8\xAF\xAF");
    }
    return 0;
}
