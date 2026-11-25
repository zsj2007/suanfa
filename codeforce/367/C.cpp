#include<bits/stdc++.h>
using namespace std;
vector<string> wrd,wrd_r;
int n;
long long num[100005],dp[100005][2];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    
    for(int i=0;i<n;i++)
    {

        cin>>num[i];
    }
    cin.ignore();
    for(int i=0;i<n;i++)
    {
        string s;
        getline(cin,s);
        wrd.push_back(s);
        reverse(s.begin(),s.end());
        wrd_r.push_back(s);
        dp[i][1]=dp[i][0]=-1;

        
    }
    dp[0][0]=0;
    dp[0][1]=num[0];


    for(int i=1;i<n;i++)
    {
        if(wrd[i]>=wrd[i-1])
        {
            dp[i][0]=dp[i-1][0];
        }
        if(wrd[i]>=wrd_r[i-1]&&dp[i-1][1]!=-1)
        {
            if(dp[i][0]==-1)
            dp[i][0]=dp[i-1][1];
            else
            {
                dp[i][0]=min(dp[i][0],dp[i-1][1]);
            }

        }
        if(wrd_r[i]>=wrd[i-1]&&dp[i-1][0]!=-1)
        {
            dp[i][1]=dp[i-1][0]+num[i];
        }
        if(wrd_r[i]>=wrd_r[i-1]&&dp[i-1][1]!=-1)
        {
            if(dp[i][1]==-1)
            dp[i][1]=dp[i-1][1]+num[i];
            else
            {
                dp[i][1]=min(dp[i][1],dp[i-1][1]+num[i]);
            }

        }

       
    }
   if(dp[n-1][0]==-1&&dp[n-1][1]==-1)
   cout<<-1<<endl;
    else if(dp[n-1][0]==-1)
    {
        cout<<dp[n-1][1]<<endl;
    }
    else if(dp[n-1][1]==-1)
    {
        cout<<dp[n-1][0]<<endl;
   }
   else{
    long long min1=min(dp[n-1][0],dp[n-1][1]);
    cout<<min1<<endl;
   }
return 0;
}