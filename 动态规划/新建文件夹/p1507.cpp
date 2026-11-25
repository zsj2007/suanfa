#include<stdio.h>
#define N 50
int h[N],t[N],k[N];
int n,H,T;
int ans;
int dp[405][405];
int max(int a,int b)
{
    if(a>b)
    return a;
    else
    return b;
}
int main()
{
    scanf("%d%d%d",&H,&T,&n);
    for(int i=0;i<n;i++)
    {
        scanf("%d%d%d",&h[i],&t[i],&k[i]);
    }
    for(int i=0;i<n;i++)
    {
        for(int j=H;j>=h[i];j--)
        {
            for(int l=T;l>=t[i];l--)
            {
                dp[j][l]=max(dp[j][l],dp[j-h[i]][l-t[i]]+k[i]);
            }
        }
}
ans=-1;
for(int i=0;i<=H;i++)
{
    for(int j=0;j<=T;j++)
    {
        if(dp[i][j]>ans)
        ans=dp[i][j];}}
printf("%d",ans);
return 0;
}