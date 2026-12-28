#include <stdio.h>
#include <string.h>
#define MAXN 1000
/* P6: static arrays represent nodes of an ordinary BST. */
static char key[MAXN][20];
static int left[MAXN],right[MAXN],depth[MAXN];
int main(void)
{
    int n,m,i,j,cur,height=0,cmp,steps,answer;
    char query[20];
    if (scanf("%d",&n)!=1 || n<1 || n>MAXN) return 0;
    for (i=0;i<n;i++) {
        if (scanf("%19s",key[i])!=1) return 0;
        left[i]=right[i]=-1;
        if (i==0) depth[i]=1;
        else {
            cur=0;
            for (;;) {
                int *child=strcmp(key[i],key[cur])<0? &left[cur]: &right[cur];
                if (*child==-1) {
                    *child=i; depth[i]=depth[cur]+1; break;
                }
                cur=*child;
            }
        }
        if (depth[i]>height) height=depth[i];
    }
    if (scanf("%d",&m)!=1 || m<1 || m>MAXN) return 0;
    for (j=0;j<m;j++) {
        if (scanf("%19s",query)!=1) return 0;
        cur=0; steps=0; answer=-1;
        while (cur!=-1) {
            steps++; cmp=strcmp(query,key[cur]);
            if (cmp==0) { answer=steps; break; }
            cur=cmp<0?left[cur]:right[cur];
        }
        printf("%d\n",answer);
    }
    printf("%d\n",height);
    return 0;
}
