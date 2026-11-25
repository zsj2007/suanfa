#include<bits/stdc++.h>
using namespace std;
#define M 100005
long long  num[M];
long long dp[M][3];
int n;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    int m=0;
    for(int i=1;i<=n;i++)
    {
        int a;
        cin>>a;
        num[a]++;
        m=max(a,m);
        
    }
    for(int i=1;i<=m;i++)
    {
        if(num[i]==0)
        {
            dp[i][0]=max(dp[i-1][1],dp[i-1][0]);
            dp[i][1]=max(dp[i-1][1],dp[i-1][0]);
        }
        dp[i][1]=dp[i-1][0]+num[i]*i;
        dp[i][0]=max(dp[i-1][1],dp[i-1][0]);
    }
    cout<<max(dp[m][1],dp[m][0])<<endl;
    return 0;

}
//检查题意，循环边界，数组开的量，中间运算溢出