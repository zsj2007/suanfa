#include<stdio.h>
int stack[105];
int top=-1;
# define ll long long
ll dp[1005];
int rmb[105],rp[105],time[105];
int n,m,r;
void zero_one(int q)
{
    for(int i=r;i>=rp[q];i--)
    {
        dp[i]=dp[i]<dp[i-rp[q]]+rmb[q]?dp[i]:dp[i-rp[q]]+rmb[q];
    }
}
ll summ()
{
    ll ans=0;
    for(int i=0;i<=top;i++)
{
        ans+=rmb[stack[i]];
    }
    return ans;
}    
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++)
    {
        scanf("%d%d%d",&rmb[i],&rp[i],&time[i]);

}
    scanf("%d%d",&m,&r);
    for(int money=1;money<=m;money++)
    {
        int num=0;
        for(int k=1;k<=n;k++)
        {
            if(rmb[k]<=money)
            {
                if(summ()+rmb[k]<=money)
                {
                    stack[++top]=k;
                    
                   for(int tmp=1;tmp<=r;tmp++)
                   {
                    dp[tmp]=dp[tmp]+time[k];
                   }
                   num++;
                }
            }
            
        }
    }