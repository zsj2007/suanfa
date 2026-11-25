#include<bits/stdc++.h>
using namespace std;
#define M 100005
long long dp[M][2],num[M];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
      int mx=0;
    for(int i=0;i<n;i++)
    {
        int a;
        cin>>a;
        num[a]++;
        mx=max(mx, a);
    }
    for(int i=1;i<=mx;i++)
    {
        dp[i][1]=dp[i-1][0]+num[i]*i;
        dp[i][0]=max(dp[i-1][1],dp[i-1][0]);//*
    }
    long long  max1=max(dp[mx][1],dp[mx][0]);
    cout<<max1<<endl;
    return 0;

}