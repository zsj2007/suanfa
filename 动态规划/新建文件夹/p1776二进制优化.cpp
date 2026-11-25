#include<stdio.h>
#define max(a,b) (a>b?a:b)
int dp[40005];
int main()
{
    int V,n;
    scanf("%d%d",&n,&V);
    for(int i=1;i<=n;i++)
    {
        int w,v,k;
        scanf("%d%d%d",&v,&w,&k);
        for(int i=1;k>0;i<<=1)
        {
            int tmp;
            if(k>=i)
            {
                tmp=i;
            }
            else
            {
                tmp=k;
                
            }
            k-=tmp;
            int nw=tmp*w,nv=tmp*v;
            for(int j=V;j>=nw;j--)
                dp[j]=max(dp[j],dp[j-nw]+nv);
                
        }
    }
    printf("%d",dp[V]);
    return 0;
}
