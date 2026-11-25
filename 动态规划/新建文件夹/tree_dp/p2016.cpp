#include<bits/stdc++.h>
using namespace std;
#define M 1506
int dp[M];
vector<int>son[M];
int dfs(int a,int b);
int ans;
int main()
{
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        int m;
        cin>>m;
        int a;
        cin>>a;
        
        for(int j=1;j<=a;j++)
        {
            int k;
            cin>>k;
            son[m].push_back(k);
            son[k].push_back(m);

        }
    }
    son[0].push_back(-1);
    dfs(0,-1);
    cout<<ans<<endl;
    return 0;


}
int dfs(int a,int b)
{
    if(son[a].size()==1)
    return 1;
    else{

    
    for(int i=0;i<son[a].size();i++)
    {if(son[a][i]==b)
    continue;
    
        int c=dfs(son[a][i],a);
        if(c==1)
        {
            if(dp[a]==0)
            {
                dp[a]=1;
                ans++;
            }
        }
        else if(c==2)
        continue;
        else if(c==3)
        {
            if(dp[a]==0)
            {
                dp[a]=1;
                ans++;
            }

        }

    }
    if(dp[a]==1)
    return 2;
    else if(dp[a]==0)
    return 3;

}}


