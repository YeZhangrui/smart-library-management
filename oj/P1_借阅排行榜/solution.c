#include <stdio.h>
#include <string.h>
#define MAXN 1000
/* P1: borrow count descending; ISBN ascending for ties. */
typedef struct { char isbn[20], title[201]; int count; } Book;
static Book a[MAXN];
static int before(const Book *x, const Book *y)
{
    if (x->count != y->count) return x->count > y->count;
    return strcmp(x->isbn, y->isbn) < 0;
}
int main(void)
{
    int n,k,i,j,swapped;
    Book tmp;
    if (scanf("%d%d",&n,&k)!=2 || n<1 || n>MAXN || k<1 || k>n) return 0;
    for (i=0;i<n;i++)
        if (scanf("%19s%200s%d",a[i].isbn,a[i].title,&a[i].count)!=3) return 0;
    /* Bubble sort; stop early if already ordered. */
    for (i=0;i<n-1;i++) {
        swapped=0;
        for (j=0;j<n-1-i;j++)
            if (before(&a[j+1],&a[j])) {
                tmp=a[j]; a[j]=a[j+1]; a[j+1]=tmp; swapped=1;
            }
        if (!swapped) break;
    }
    for (i=0;i<k;i++) printf("%d %s %s %d\n",i+1,a[i].isbn,a[i].title,a[i].count);
    return 0;
}
