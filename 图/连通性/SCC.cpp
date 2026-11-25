#include<bits/stdc++.h>
using namespace std;
#define M 300005
#define INF 1000000007
int dfn[M];//dfs的时间序列
int low[M];//一个点可以返回的最早祖先的dfs序
int scc[M];//属于第几个强连通分量
stack<int> st;//dfs到的点会被压入栈里面，并打上标记；会在输出一整个强连通分量时被弹出栈
int ins[M];
int cnt;
vector<int> g[M];
long long num[M];
int timer;

void dfs(int a)
{
    dfn[a]=low[a]=++cnt;
    st.push(a);
    ins[a]=1;
    for(int i=0;i<g[a].size();i++)
    {
        if(!dfn[g[a][i]])
        {
            dfs(g[a][i]);
            low[a]=min(low[a],low[g[a][i]]);
        }
        else if(ins[g[a][i]]){
            low[a]=min(low[a],dfn[g[a][i]]);

        }//直接间接分别用dfn和low
    }
    if(dfn[a]==low[a])//一个强连通分量的根
    {
        ++timer;
        int b;
        
        while(a!=b)
        {
            b=st.top();
            st.pop();
            ins[b]=0;
            scc[b]=timer;
          
        }
    
   
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    /*int t;
    cin>>t;
    
    for(int i=1;i<=t;i++)
    {
        cin>>num[i];
    }
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        g[a].push_back(b);
    }*/
    for(int i=1;i<=t;i++)
    {
        if(!dfn[i])
        {
            dfs(i);
        }
    }
   

    return 0;


}