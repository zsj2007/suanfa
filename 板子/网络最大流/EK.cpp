#include<bits/stdc++.h>
using namespace std;

#define M 200005

using ll=long long;

struct Edge
{
    int to;
    int nxt;
    ll cap;
};

Edge edge[2*M];
int h[M],cnt=1;
int n,m,s,t;

int pre[M];
ll flow[M];

// 添加一条有向边，同时建立反向残量边
void add(int u,int v,ll c)
{
    // 正向边
    edge[++cnt]={v,h[u],c};
    h[u]=cnt;

    // 反向边
    edge[++cnt]={u,h[v],0};
    h[v]=cnt;
}

// BFS 寻找一条增广路
ll bfs()
{
    memset(pre,0,sizeof(pre));

    queue<int> qu;

    qu.push(s);
    pre[s]=-1;
    flow[s]=LLONG_MAX;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            // 已经访问过
            if(pre[v]!=0)
                continue;

            // 没有剩余容量
            if(edge[i].cap<=0)
                continue;

            pre[v]=i;

            // 当前路径的瓶颈容量
            flow[v]=min(flow[u],edge[i].cap);

            if(v==t)
                return flow[v];

            qu.push(v);
        }
    }

    return 0;
}e

ll EK()
{
    ll ans=0;

    while(true)
    {
        ll delta=bfs();

        if(delta==0)
            break;

        ans+=delta;

        // 从汇点沿着 pre[] 回溯到源点
        for(int v=t;v!=s;)
        {
            int i=pre[v];

            // 正向残量减少
            edge[i].cap-=delta;

            // 反向残量增加
            edge[i^1].cap+=delta;

            // 回到上一节点
            v=edge[i^1].to;
        }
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

    cout<<EK()<<'\n';

    return 0;
}