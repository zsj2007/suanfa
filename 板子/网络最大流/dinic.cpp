#include<bits/stdc++.h>
using namespace std;

#define M 200005

using ll=long long;

const ll INF=LLONG_MAX;

struct Edge
{
    int to;
    int nxt;
    ll cap;
};

Edge edge[2*M];
int h[M],cnt=1;
int n,m,s,t;

int dep[M]; // 节点层数
int cur[M]; // 当前弧

// 添加正向边和反向边
void add(int u,int v,ll c)
{
    edge[++cnt]={v,h[u],c};
    h[u]=cnt;

    edge[++cnt]={u,h[v],0};
    h[v]=cnt;
}

// BFS 建立分层图
bool bfs()
{
    memset(dep,-1,sizeof(dep));

    queue<int> qu;
    qu.push(s);
    dep[s]=0;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            if(edge[i].cap>0 && dep[v]==-1)
            {
                dep[v]=dep[u]+1;
                qu.push(v);
            }
        }
    }

    return dep[t]!=-1;
}

// DFS 在分层图中增广
ll dfs(int u,ll limit)
{
    if(u==t)
        return limit;

    ll used=0;

    for(int &i=cur[u];i;i=edge[i].nxt)
    {
        int v=edge[i].to;

        if(edge[i].cap>0 && dep[v]==dep[u]+1)
        {
            ll f=dfs(v,min(limit-used,edge[i].cap));

            edge[i].cap-=f;
            edge[i^1].cap+=f;

            used+=f;

            if(used==limit)
                break;
        }
    }

    return used;
}

// Dinic 最大流
ll dinic()
{
    ll ans=0;

    while(bfs())
    {
        // 初始化当前弧
        for(int i=1;i<=n;i++)
            cur[i]=h[i];

        ll f;

        while((f=dfs(s,INF))>0)
            ans+=f;
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>s>>t;

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll c;
        cin>>u>>v>>c;

        add(u,v,c);
    }

    cout<<dinic()<<'\n';

    return 0;
}