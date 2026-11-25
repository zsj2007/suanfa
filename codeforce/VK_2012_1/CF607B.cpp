#include<bits/stdc++.h>
using namespace std;
#define M 505
int n,num[M],dp[M][M];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    memset(dp,0x3f,sizeof(dp));
    for(int l=0;l<n;l++)
    {
        for(int i=1,j=i+l;j<=n;i++,j++)
        {
            if(num[i]==num[j])
            {
                if(l<2)
                dp[i][j]=1;
                else
                {
                    dp[i][j]=min(dp[i][j],dp[i+1][j-1]);
                }
            }
            
                for(int k=i;k<j;k++)
                {
                    dp[i][j]=min(dp[i][j],dp[i][k]+dp[k+1][j]);
                }


            
        }

    }
    cout<<dp[1][n]<<endl;
    return 0;
}