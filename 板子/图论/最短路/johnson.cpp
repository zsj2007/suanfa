#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=5005;    // 点数组容量
const int MAXE=1000005; // 实际存储的有向边容量
const ll INF=LLONG_MAX/4;

// 保守的数值安全条件：
// 4*n*最大边权绝对值 < INF

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数

// ==================== 链式前向星 ====================

struct Edge
{
    int from; // 边的起点，BF使用
    int to;   // 边的终点
    int nxt;  // 同一起点的下一条边编号
    ll val;   // 原始边权，允许为负
};

Edge edge[MAXE];

int h[MAXV]; // h[u]: 节点u的第一条出边编号
int cnt=0;   // 实际存储的有向边数量

void add(int u,int v,ll w)
{
    edge[++cnt]={u,v,h[u],w};
    h[u]=cnt;
}

// ==================== Bellman-Ford ====================

ll pot[MAXV];
// pot[u]: 节点u的势能
// 即超级源点到u的最短距离

ll last[MAXV];
// 上一轮BF计算得到的势能

bool bellman_ford()
{
    // 所有节点距离初始化为0
    // 等价于增加一个超级源点
    fill(pot+1,pot+n+1,0);

    for(int k=1;k<=n;k++)
    {
        // 备份上一轮结果
        copy(pot+1,pot+n+1,last+1);

        bool changed=false;

        // 遍历所有原图中的边
        for(int i=1;i<=cnt;i++)
        {
            int u=edge[i].from;
            int v=edge[i].to;
            ll w=edge[i].val;

            if(pot[v]>last[u]+w)
            {
                pot[v]=last[u]+w;
                changed=true;

                // 第n轮仍然能够松弛
                // 说明整张图存在负权环
                if(k==n)
                    return false;
            }
        }

        // 没有更新，提前结束
        if(!changed)
            break;
    }

    return true;
}

// ==================== 优先队列 ====================

struct Node
{
    int po; // 节点编号
    ll di;  // 重新赋权后的距离快照

    bool operator <(const Node& b)const
    {
        return di>b.di;
    }
};

// ==================== Dijkstra ====================

ll dis[MAXV];
// dis[u]: 重新赋权后，源点到u的最短距离
// 注意：不是原图的最短距离

bool vis[MAXV];
// vis[u]: 节点u的最短距离是否已经确定

void dijkstra(int st)
{
    // st: 本轮Dijkstra的源点

    fill(dis+1,dis+n+1,INF);
    fill(vis+1,vis+n+1,false);

    priority_queue<Node> qu;

    dis[st]=0;
    qu.push({st,0});

    while(!qu.empty())
    {
        int u=qu.top().po;
        qu.pop();

        if(vis[u])
            continue;

        vis[u]=true;

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            // Johnson核心：重新赋权
            // BF成功结束后，新边权一定非负
            ll w=edge[i].val+pot[u]-pot[v];

            // 普通Dijkstra松弛
            if(dis[v]>dis[u]+w)
            {
                dis[v]=dis[u]+w;
                qu.push({v,dis[v]});
            }
        }
    }
}

// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll w;

        cin>>u>>v>>w;

        add(u,v,w);

        // 如果是无向图，取消下面的注释
        // add(v,u,w);
    }

    // 第一步：计算势能，检测负权环
    if(!bellman_ford())
    {
        cout<<"Negative Cycle\n";
        return 0;
    }

    // 第二步：以每个节点为源点运行Dijkstra
    for(int st=1;st<=n;st++)
    {
        dijkstra(st);

        for(int v=1;v<=n;v++)
        {
            if(dis[v]==INF)
            {
                cout<<"INF ";
            }
            else
            {
                // 第三步：恢复原图中的最短距离
                cout<<dis[v]-pot[st]+pot[v]<<' ';
            }
        }

        cout<<'\n';
    }

    return 0;
}