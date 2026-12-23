#include<bits/stdc++.h>
using namespace std;
#define M 250005
string s;
int dp[M][2];
int n;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
        cin>>n;
        cin>>s;
        memset(dp,0,sizeof(dp));
        dp[0][0]=1;
        for(int i=1;i<n;i++)
        {
            if(s[i]=='0')
            {
               
            
            if(dp[i-1][1]==1)
            dp[i][0]=1;
            if(dp[i-1][0]==1)
            dp[i][1]=1;
            if(i>=2)
            {
                 if(dp[i-2][1]==1)
            dp[i][0]=1;
            if(dp[i-2][0]==1)
            dp[i][1]=1;
            }
            }}
        if(dp[n-1][0]==1)
        {
            cout<<"YES"<<endl;

        }
        else
        cout<<"NO"<<endl;

    }
    return 0;
}