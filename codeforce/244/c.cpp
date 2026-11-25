#include<bits/stdc++.h>
using namespace std;
#define M 300005
#define INF 1000000007
int dfn[M],low[M],scc[M];
stack<int> st;
int ins[M];
int cnt;
vector<int> g[M];
long long num[M];
int timer;
long long  min1,nub,ans1;
long long ans2=1;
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

        }
    }
    if(dfn[a]==low[a])
    {
        ++timer;
        int b;
        min1=0x3f3f3f3f3f;
        nub=0;
        while(a!=b)
        {
            b=st.top();
            st.pop();
            ins[b]=0;
            scc[b]=timer;
            if(num[b]<min1)
            {
                min1=num[b];
                nub=1;

            }
            else if(min1==num[b])
            {
                nub++;
            }
        }
    
    ans1+=min1;
    nub%=INF;
    ans2*=nub;
    ans2%=INF;
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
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
    }
    for(int i=1;i<=t;i++)
    {
        if(!dfn[i])
        {
            dfs(i);
        }
    }
    cout<<ans1<<' '<<ans2<<endl;

    return 0;


}