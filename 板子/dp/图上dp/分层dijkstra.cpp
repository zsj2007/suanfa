#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXV = 100005; // 点数组容量
const int MAXE = 200005; // 有向边数组容量，无向边需要乘2
const int MAXK = 4;      // 最大状态层数，按题目修改

const ll INF = LLONG_MAX / 4;

int n,m;
// n：原图节点数量
// m：输入边数

int st,go;
// st：起点
// go：终点，只求单目标时使用

int K;
// K：实际状态层数
// 状态编号为0~K-1

int del; // 本题定额优惠券的减免费用


// ==================== 链式前向星 ====================

struct Bran
{
    int nxt;
    int to;
    ll val;
};

Bran bran[MAXE];

int h[MAXV];
int cnt;

// 添加有向边
void add(int u,int v,ll w)
{
    bran[++cnt].nxt = h[u];
    bran[cnt].to = v;
    bran[cnt].val = w;
    h[u] = cnt;
}

// 多组数据初始化
void init()
{
    cnt = 0;
    fill(h+1,h+n+1,0);
}


// ==================== 优先队列 ====================

struct node
{
    int po; // 原图节点编号
    ll di;  // 入堆时的距离快照
    int kk; // 当前状态编号

    // 小根堆，距离较小的状态优先
    bool operator <(const node& b) const
    {
        return di > b.di;
    }
};

priority_queue<node> qu;


// ==================== DP状态 ====================

ll dis[MAXV][MAXK];
bool vis[MAXV][MAXK];

// dis[u][k]：从起点到达节点u，处于状态k的最小费用
// vis[u][k]：该状态的最短距离是否已经确定


// ==================== 通用松弛函数 ====================

// 从状态(u,k)转移到状态(v,nk)
// 本次转移的费用为w

void relax(int u,int k,int v,int nk,ll w)
{
    // 防止距离超出INF表示范围
    if(w >= INF || dis[u][k] > INF-w)
        return;

    if(dis[v][nk] > dis[u][k]+w)
    {
        dis[v][nk] = dis[u][k]+w;

        qu.push({v,dis[v][nk],nk});
    }
}


// ==================== 分层Dijkstra ====================

void dijkstra()
{
    // 初始化全部状态
    for(int i=1;i<=n;i++)
    {
        fill(dis[i],dis[i]+K,INF);
        fill(vis[i],vis[i]+K,false);
    }

    // 清空优先队列，支持多次调用
    while(!qu.empty())
        qu.pop();


    // ----------------------------------------
    // 修改位置1：初始状态
    // ----------------------------------------

    dis[st][0] = 0;
    qu.push({st,0,0});


    while(!qu.empty())
    {
        node a = qu.top();
        qu.pop();

        int u = a.po;
        int k = a.kk;

        // 跳过已经确定最短距离的状态
        if(vis[u][k])
            continue;

        vis[u][k] = true;

        // 遍历原图出边
        for(int i=h[u];i;i=bran[i].nxt)
        {
            int v = bran[i].to;
            ll w = bran[i].val;


            // ========================================
            // 修改位置2：状态转移（核心）
            //
            // relax(u,k,v,nk,cost);
            //
            // 从节点u的状态k
            // 转移到节点v的状态nk
            // 转移费用为cost
            // ========================================


            // 本题状态定义：
            // 0：两张券都没有使用
            // 1：使用了半价券
            // 2：使用了定额券
            // 3：两张券都使用了


            // 情况1：正常通过道路
            relax(u,k,v,k,w);


            // 情况2：使用半价券
            if(!(k & 1))
            {
                relax(u,k,v,k|1,w/2);
            }


            // 情况3：使用定额券
            if(!(k & 2))
            {
                relax(u,k,v,k|2,max(0LL,w-del));
            }
        }
    }
}


// ==================== 答案读取 ====================

// 修改位置3：哪些最终状态合法
// 本题所有状态均合法，因此取最小值

ll getans(int u)
{
    ll ans = INF;

    for(int k=0;k<K;k++)
        ans = min(ans,dis[u][k]);

    return ans == INF ? -1 : ans;
}


// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while(T--)
    {
        cin >> n >> m >> del;

        K = 4; // 本题共4种状态

        init();

        for(int i=0;i<m;i++)
        {
            int u,v;
            ll w;

            cin >> u >> v >> w;

            add(u,v,w);
            add(v,u,w); // 有向图删除这一句
        }

        st = 1;

        dijkstra();

        for(int i=1;i<=n;i++)
        {
            cout << getans(i);
            cout << (i==n ? '\n' : ' ');
        }
    }

    return 0;
}