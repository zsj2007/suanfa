#include<bits/stdc++.h>
using namespace std;
int T,n;
long long a[1005],s[1005],dp[1005][1005];
int main()
{
    cin>>T;

    while(T--)
    {
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            s[i]=s[i-1]+a[i];
        }
        memset(dp,0x3f,sizeof(dp));

        for(int i=1;i<=n;i++)
            dp[i][i]=0;

        for(int len=2;len<=n;len++)
        {
            for(int i=1;i+len-1<=n;i++)
            {
                int j=i+len-1;

                for(int k=i;k<j;k++)
                {
                    dp[i][j]=min(
                        dp[i][j], dp[i][k]+dp[k+1][j]+s[j]-s[i-1]);
                }
                }
        }
        cout<<dp[1][n]<<endl;
    }
    return 0;
}