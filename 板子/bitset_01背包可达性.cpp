#include<bits/stdc++.h>
using namespace std;

bitset<100005> dp;

int main()
{
    int n,W;
    cin>>n>>W;

    dp[0]=1;

    for(int i=0;i<n;i++)
    {
        int x;
        cin>>x;
        dp|=(dp<<x);
    }

    cout<<dp[W]<<endl;

    return 0;
}