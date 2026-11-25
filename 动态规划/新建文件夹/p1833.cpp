#include<stdio.h>//混合背包：有的物品只能用一次，有的物品可以用多次
#define mmax(a,b) (a>b?a:b)//Linux C 语言：永远不要用 max、min 做宏名或函数名！
#define ll long long
#include<stdlib.h>
ll dp[100005];
ll time[100005];
ll beauty[100005];
int n,m,op;
int cmp(const void *a,const void *b)
{
    if(*(ll*)a>*(ll*)b)
    {
        return 1;
    }
    else if(*(ll*)a==*(ll*)b)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}
void wanquan(int x,int y)
{
    for(int i=x;i<=m;i++)
    {
        dp[i]=mmax(dp[i],dp[i-x]+y);
    }
}
void zero_one(int x,int y)
{
    for(int i=m;i>=x;i--)
    {
        dp[i]=mmax(dp[i],dp[i-x]+y);
    }
}
int main()
{
    int h1,h2,m1,m2;
    scanf("%d:%d %d:%d",&h1,&m1,&h2,&m2);
    m=(h2-h1)*60+m2-m1;
    scanf("%d",&n);
    for(int i=1;i<=n;i++)
    {
        scanf("%lld%lld%d",&time[i],&beauty[i],&op);
        if(op==0)
        {
            wanquan(time[i],beauty[i]);

        }
        else{
            /*for(int j=1;j<=op;j++)
            {
                zero_one(time[i],beauty[i]);
            }*/
            for(int k=1;op>0;k<<=1)
            {
                int tmp;
                if(op>=k)
                {
                    tmp=k;
                }
                else{
                    tmp=op;
                }
                zero_one(tmp*time[i],tmp*beauty[i]);
                op-=tmp;
                
            }
        }
    }
    qsort(dp,m+1,sizeof(dp[0]),cmp);
    printf("%lld",dp[m]);
    return 0;
}
