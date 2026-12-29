#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int M=100005;

ll dp[M][11];
ll a[M];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;

    while(T--)
    {
        int n,k;
        cin>>n>>k;

        for(int i=1;i<=n;i++)
            cin>>a[i];

        // dp[i][j]：第i天结束时，
        // 连续刷题j天所能获得的最大收益
        fill(dp[0],dp[0]+k+1,-1);
        dp[0][0]=0;

        for(int i=1;i<=n;i++)
        {
            // 今天休息，连续刷题天数清零
            dp[i][0]=-1;

            for(int j=0;j<=k;j++)
                dp[i][0]=max(dp[i][0],dp[i-1][j]);

            // 今天刷题，连续刷题天数增加1
            for(int j=1;j<=k;j++)
            {
                if(dp[i-1][j-1]==-1)
                    dp[i][j]=-1;
                else
                    dp[i][j]=dp[i-1][j-1]+a[i];
            }
        }

        // 最后一天可以休息，也可以刷题
        ll ans=0;

        for(int j=0;j<=k;j++)
            ans=max(ans,dp[n][j]);

        cout<<ans<<'\n';
    }

    return 0;
}