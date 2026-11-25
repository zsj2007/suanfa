#include<bits/stdc++.h>
using namespace std;
struct Node
{
    long long size1;
    long long val;
};
Node node[3003];
long long dp[5][3003];
int main()
{
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        cin>>node[i].size1;
    }
    for(int i=0;i<n;i++)
    {
        cin>>node[i].val;
    }
    memset(dp,0x3f,sizeof(dp));
    for(int i=0;i<n;i++)
    {
        dp[1][i]=node[i].val;
        for(int j=0;j<i;j++)
        {
            if(node[j].size1<node[i].size1)
            {
                dp[2][i]=min(dp[2][i],dp[1][i]+dp[1][j]);
                dp[3][i]=min(dp[3][i],dp[1][i]+dp[2][j]);

            }
        }
    }
    long long ans=dp[0][0];
    for(int i=0;i<n;i++)
    {
        ans=min(ans,dp[3][i]);
    }
    if(ans==dp[0][0])
    {
        cout<<-1<<endl;
    }
    else
    cout<<ans<<endl;
    return 0;
}
