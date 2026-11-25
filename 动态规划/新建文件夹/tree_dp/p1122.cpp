#include<bits/stdc++.h>
using namespace std;
#define INF -0x3f3f3f3f
int n;
#define ll long long 
ll dp[16005];
ll num[16005];
ll ans;

vector<int>son[16005];
void dfs(int a ,int b);
int main()
{
    ans=INF;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    for(int i=1;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        son[a].push_back(b);
        son[b].push_back(a);



    }
    dfs(1,0);
    cout<< ans<<endl;
    return 0;

}
  void dfs(int a,int b)
  {
   ll temp=0;
        for(int i=0;i<son[a].size();i++)
        {
            if(son[a][i]==b)
            continue;
            else
            {
                dfs(son[a][i],a);
                temp+=max(0ll,dp[son[a][i]]);
                
            }
            
        }
        dp[a]=num[a]+temp;
        ans=max(ans,dp[a]);
        return;
    
  }