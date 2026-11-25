#include<bits/stdc++.h>
#define M 3005
using namespace std;
vector<int>dp[M];
int bi[M],di[M];
vector<int>son[M];
void dfs(int a);
int main()
{
    int n,m;
    cin>>n>>m;
    for(int i=1;i<=n-m;i++)
    {
        int num;
        cin>>num;
        for(int j=1;j<=num;j++)
        {
            int q,w;
            cin>>q>>w;
            son[i].push_back(q);
            
            bi[q]=w;
        }
    }
    for(int i=n-m+1;i<=n;i++)
    {
        int t;
        cin>>t;
        di[i]=t;
        di[i]-=bi[i];
    }
    dfs(1);
    int temp=dq[1].size();
    int flag=1;
    for(int i=temp;i>=1;i--)
    {
        if(dp[1][i]>=0)
        {
            cout>>i>>endl;
            flag=0;
            break;
        }
    }
    if(flag==1)
    {
        cout<<"0"<<endl;
    }
    return 0;
}
void dfs(int a)
{
    if(son[a].size()==0)
    {
        dp[a][1]=di[a]1;
        return;
    }
    for(int i=1;i<=son[a].size();i++)
    {
        dfs(son[a][i]);
        dp[a][]

    }
}

