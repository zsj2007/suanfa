#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=500005;   // 点数组容量
const int MAXE=1000005;  // 实际存储的有向边容量
const ll INF=LLONG_MAX/4;

// 必须保证 n * 最大边权绝对值 < INF

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数

int st,go;
// st: 源点
// go: 目标点，按需使用

// ==================== 边集数组 ====================

struct Edge
{
    int from; // 边的起点
    int to;   // 边的终点
    ll val;   // 边的权值，允许为负
};

Edge edge[MAXE];

int cnt=0; // 实际存储的有向边数量

void add(int u,int v,ll w)
{
    edge[++cnt]={u,v,w};
}

// ==================== Bellman-Ford ====================

ll dis[MAXV];
// dis[v]: 当前找到的最短距离

ll last[MAXV];
// last[v]: 上一轮松弛结束后的距离

bool bellman_ford()
{
    fill(dis+1,dis+n+1,INF);

    dis[st]=0;

    // 第1~n-1轮求最短路
    // 第n轮检测负权环
    for(int k=1;k<=n;k++)
    {
        bool changed=false;
        // 本轮是否发生过成功松弛

        // 备份上一轮距离
        // 只需要备份所有边的起点
        // 避免每轮扫描整个点数组
        for(int i=1;i<=cnt;i++)
        {
            int u=edge[i].from;
            last[u]=dis[u];
        }

        // 遍历所有边，尝试松弛
        for(int i=1;i<=cnt;i++)
        {
            int u=edge[i].from;
            int v=edge[i].to;
            ll w=edge[i].val;

            // 起点不可达，不能进行松弛
            if(last[u]==INF)
                continue;

            if(dis[v]>last[u]+w)
            {
                dis[v]=last[u]+w;
                changed=true;

                // 第n轮仍然能够松弛
                // 说明存在源点可达的负权环
                if(k==n)
                    return false;
            }
        }

        // 本轮没有任何更新，说明已经收敛
        if(!changed)
            break;
    }

    return true;
    // true: 不存在源点可达的负权环
    // false: 存在源点可达的负权环
}

// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>st;

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll w;

        cin>>u>>v>>w;

        add(u,v,w);

        // 无向图取消下面的注释
        // add(v,u,w);
    }

    if(!bellman_ford())
    {
        cout<<"Negative Cycle\n";
        return 0;
    }

    for(int i=1;i<=n;i++)
    {
        if(dis[i]==INF)
            cout<<"INF ";
        else
            cout<<dis[i]<<' ';
    }

    cout<<'\n';

    return 0;
}