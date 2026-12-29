#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXV = 5005;
const int MAXE = 10005; // 无向边需要存储两次
const ll INF = LLONG_MAX / 4;

int n,m;


// ==================== 原始边 ====================

struct Edge
{
    int u,v; // 道路的两个端点
    ll w;    // 道路费用
    int b;   // 美丽值
};

Edge e[MAXE];

// 按照美丽值从小到大排序
bool cmp(const Edge &a,const Edge &b)
{
    return a.b < b.b;
}


// ==================== 链式前向星 ====================

struct Bran
{
    int nxt;
    int to;
    ll val;
};

Bran bran[MAXE];

int h[MAXV];
int cnt = 0;

// 添加有向边
void add(int u,int v,ll w)
{
    bran[++cnt].nxt = h[u];
    bran[cnt].to = v;
    bran[cnt].val = w;
    h[u] = cnt;
}


// ==================== 优先队列 ====================

struct node
{
    int po; // 节点编号
    ll di;  // 入堆时的距离

    bool operator<(const node& b) const
    {
        return di > b.di;
    }
};


// ==================== Dijkstra ====================

bool vis[MAXV];

ll d1[MAXV]; // 正向：从1到各节点的最短距离
ll dn[MAXV]; // 反向：从各节点到n的最短距离

// s：起点
// dis：用于保存最短距离的数组
void dijkstra(int s,ll dis[])
{
    fill(dis+1,dis+n+1,INF);
    fill(vis+1,vis+n+1,false);

    priority_queue<node> qu;

    dis[s] = 0;
    qu.push({s,0});

    while(!qu.empty())
    {
        node a = qu.top();
        qu.pop();

        int u = a.po;

        if(vis[u])
            continue;

        vis[u] = true;

        for(int i = h[u]; i; i = bran[i].nxt)
        {
            int v = bran[i].to;
            ll w = bran[i].val;

            if(dis[v] > dis[u]+w)
            {
                dis[v] = dis[u]+w;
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

    cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        cin >> e[i].u >> e[i].v
            >> e[i].w >> e[i].b;
    }

    // 起点就是终点
    if(n == 1)
    {
        cout << 0 << '\n';
        return 0;
    }

    // 按照美丽值排序
    sort(e+1,e+m+1,cmp);

    ll ans = INF;

    // 每次处理一组美丽值相同的道路
    int l = 1;

    while(l <= m)
    {
        int r = l;

        // 找到美丽值相同的一组边
        while(r+1 <= m && e[r+1].b == e[l].b)
            r++;

        // ==============================
        // 1. 添加当前美丽值的所有道路
        //
        // 此时图中所有边的美丽值
        // 都不超过 e[l].b
        // ==============================

        for(int i = l; i <= r; i++)
        {
            add(e[i].u,e[i].v,e[i].w);
            add(e[i].v,e[i].u,e[i].w);
        }


        // ==============================
        // 2. 正向、反向最短路
        // ==============================

        dijkstra(1,d1);
        dijkstra(n,dn);


        // ==============================
        // 3. 枚举当前美丽值的免费边
        // ==============================

        for(int i = l; i <= r; i++)
        {
            int u = e[i].u;
            int v = e[i].v;

            // 方向一：1 -> u -> v -> n
            // u到v的道路免费
            if(d1[u] != INF && dn[v] != INF)
                ans = min(ans,d1[u]+dn[v]);

            // 方向二：1 -> v -> u -> n
            // v到u的道路免费
            if(d1[v] != INF && dn[u] != INF)
                ans = min(ans,d1[v]+dn[u]);
        }

        // 费用非负，0已经是最优答案
        if(ans == 0)
            break;

        // 处理下一组美丽值
        l = r+1;
    }

    cout << (ans == INF ? -1 : ans) << '\n';

    return 0;
}