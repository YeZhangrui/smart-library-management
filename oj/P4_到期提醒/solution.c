#include <stdio.h>
#include <string.h>
#define MAXN 1000
/* P4: filter then sort by date, reader ID, book title. */
typedef struct { int id,due; char title[201]; } Record;
static Record a[MAXN];
static int before(const Record *x,const Record *y)
{
    if (x->due!=y->due) return x->due<y->due;
    if (x->id!=y->id) return x->id<y->id;
    return strcmp(x->title,y->title)<0;
}
int main(void)
{
    int today,n,i,j,m=0;
    Record r,tmp;
    if (scanf("%d%d",&today,&n)!=2 || n<1 || n>MAXN) return 0;
    for (i=0;i<n;i++) {
        if (scanf("%d%200s%d",&r.id,r.title,&r.due)!=3) return 0;
        if (r.due<=today) a[m++]=r;
    }
    for (i=0;i<m-1;i++)
        for (j=0;j<m-1-i;j++)
            if (before(&a[j+1],&a[j])) {
                tmp=a[j]; a[j]=a[j+1]; a[j+1]=tmp;
            }
    printf("%d\n",m);
    for (i=0;i<m;i++) {
        /* Overdue / due today, encoded as UTF-8. */
        const char *state=a[i].due<today?
            "\xE5\xB7\xB2\xE9\x80\xBE\xE6\x9C\x9F":
            "\xE4\xBB\x8A\xE5\xA4\xA9\xE5\x88\xB0\xE6\x9C\x9F";
        printf("%d %s %d %s\n",a[i].id,a[i].title,a[i].due,state);
    }
    return 0;
}
