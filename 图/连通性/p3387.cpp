#include <bits/stdc++.h>
using namespace std;

#define N 10005
#define M 100005

// ================= 原图 =================

struct Edge
{
    int to, nxt;
} edge[M];

int h[N], cnt = 1;

void add(int u, int v)
{
    edge[++cnt].to = v;
    edge[cnt].nxt = h[u];
    h[u] = cnt;
}

// ================= Tarjan =================

int dfn[N], low[N], timer;

int st[N], top;
bool in_stack[N];

int scc[N];          // 每个原节点属于哪个 SCC
int scc_cnt;         // SCC 数量

int w[N];            // 原节点点权
long long sum[N];    // 每个 SCC 的总点权

void tarjan(int u)
{
    dfn[u] = low[u] = ++timer;

    st[++top] = u;
    in_stack[u] = true;

    for(int i = h[u]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;

        if(!dfn[v])
        {
            tarjan(v);

            low[u] = min(low[u], low[v]);
        }
        else if(in_stack[v])
        {
            low[u] = min(low[u], dfn[v]);
        }
    }

    // u 是一个 SCC 的根
    if(low[u] == dfn[u])
    {
        ++scc_cnt;

        while(true)
        {
            int x = st[top--];

            in_stack[x] = false;

            scc[x] = scc_cnt;

            // 缩点后的点权
            sum[scc_cnt] += w[x];

            if(x == u)
                break;
        }
    }
}


// ================= 缩点后的 DAG =================

struct Edge2
{
    int to, nxt;
} edge2[M];

int h2[N], cnt2;

void add2(int u, int v)
{
    edge2[++cnt2].to = v;
    edge2[cnt2].nxt = h2[u];
    h2[u] = cnt2;
}


long long dp[N];


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;

    cin >> n >> m;

    for(int i = 1; i <= n; i++)
        cin >> w[i];

    for(int i = 1; i <= m; i++)
    {
        int u, v;
        cin >> u >> v;

        add(u, v);
    }


    // 1. Tarjan 找 SCC
    for(int i = 1; i <= n; i++)
    {
        if(!dfn[i])
            tarjan(i);
    }


    // 2. 缩点
    for(int u = 1; u <= n; u++)
    {
        for(int i = h[u]; i; i = edge[i].nxt)
        {
            int v = edge[i].to;

            int a = scc[u];
            int b = scc[v];

            // 不在同一个 SCC，才保留这条边
            if(a != b)
            {
                add2(a, b);
            }
        }
    }


    // 3. DAG DP
    //
    // Tarjan SCC 编号是逆拓扑序：
    //
    // 原来：
    // A -> B -> C
    //
    // 可能编号：
    // A=3 B=2 C=1
    //
    // 我们定义：
    // dp[u] = 从 u 出发最大能拿多少
    //
    // dp[u] 依赖后继 dp[v]
    //
    // 所以编号从小到大算即可

    long long ans = 0;

    for(int u = 1; u <= scc_cnt; u++)
    {
        dp[u] = sum[u];

        for(int i = h2[u]; i; i = edge2[i].nxt)
        {
            int v = edge2[i].to;

            dp[u] = max(dp[u],
                        sum[u] + dp[v]);
        }

        ans = max(ans, dp[u]);
    }


    cout << ans << '\n';

    return 0;
}