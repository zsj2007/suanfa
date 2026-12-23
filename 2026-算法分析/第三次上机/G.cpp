#include<bits/stdc++.h>
using namespace std;
#define M 200005
int n,l,k;
long long num[M],dp[M][25];
deque<pair<long long,int>>dq[25];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>l>>k;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    memset(dp,0x3f,sizeof(dp));
    dp[0][0]=0;
    for(int i=0;i<=k;i++)
    {
        dq[i].push_front({0,0});
    }
    for(int i=1;i<=n;i++)
    {
        for(int ticket=0;ticket<=i&&ticket<=k;ticket++)
        {
        /*for(int j=max(i-l,0);j<=i-1;j++)
        {
            
                dp[i][ticket]=min(dp[i][ticket],dp[j][ticket]+num[i]);
                if(ticket>0)
                {
                    dp[i][ticket]=min(dp[i][ticket],dp[j][ticket-1]);
                }
            
        }
                */
               dp[i][ticket]=min(dp[i][ticket],(dq[ticket].front().first)+num[i]);
               if(ticket>0)
               {
                dp[i][ticket]=min(dp[i][ticket],(long long)dq[ticket-1].front().first);
               }
              /* while((dp[i][ticket]<(dq[ticket].front().first)||(i-dq[ticket].front().second)>=l))
               {
                dq[ticket].pop();
               }
               dq[ticket].push({dp[i][ticket],i});*/
        }
       for(int ticket=0;ticket<=i&&ticket<=k;ticket++)
       {
        while(!dq[ticket].empty()&&i-dq[ticket].front().second>=l)
        {
            dq[ticket].pop_front();
        }
        while(!dq[ticket].empty()&&dq[ticket].back().first>dp[i][ticket])
        {
            dq[ticket].pop_back();
        }
        dq[ticket].push_back({dp[i][ticket],i});
       }
    }
    long long ans=LLONG_MAX;
    for(int i=0;i<=min(n,k);i++)
    {
        ans=min(ans,dp[n][i]);
    }
    cout<<ans<<endl;
    return 0;

}