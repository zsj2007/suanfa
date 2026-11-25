#include<bits/stdc++.h>
using namespace std;
long long dp[1005];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;;
    dp[1]=1;
    for(int i=2;i<=n;i++)
    {
        for(int j=1;j<i;j++)
        {
            dp[i]+=dp[j]*dp[i-j];
        }
    }

cout<<"n  : P(n)"<<endl;
if(n<=9)
{
for(int i=1;i<=n;i++)
{
    cout<<i<<"  : "<<dp[i]<<endl;
}
}else{
    for(int i=1;i<=9;i++)
{
    cout<<i<<"  : "<<dp[i]<<endl;
}
for(int i=10;i<=n;i++)
{
    cout<<i<<" : "<<dp[i]<<endl;
}
}
return 0;
}