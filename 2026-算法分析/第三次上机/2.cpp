#include<bits/stdc++.h>
using namespace std;
#define M 10000005
int n;
long long p[M];
long long dp[10005];
int k;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    vector<vector<int>>num(n+1);
    for(int i=1;i<=n;i++)
    {
        cin>>p[i];
    }
    memset(dp,0,sizeof(dp));
    dp[0]=0;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(i-j>=0)
            {
        if(dp[i]<=dp[i-j]+p[j])
        {
            dp[i]=max(dp[i],dp[i-j]+p[j]);
        if(!(num[i].empty()))
        {
            num[i].pop_back();
            num[i].push_back(j);
        }
        else
        {
            num[i].push_back(j);
        }
        }
        }
     }
    }
    cout<<dp[n]<<endl;
    vector<int>tmp;
    while(n!=0)
    {
        tmp.push_back(num[n][0]);
        n=n-num[n][0];
    }
    cout<<tmp.size()<<endl;
    for(int i=0;i<tmp.size();i++)
    {
        cout<<tmp[i]<<' ';
    }
    return 0;}
