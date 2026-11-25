#include <bits/stdc++.h>
using namespace std;

#define N 155
#define M 10005

struct Edge
{
    int to;
    int nxt;
} edge[M];

int h[N];
int cnt = 1;   // 从2开始编号，保证成对边可以 i^1

int dfn[N];
int low[N];
int timer;

vector<pair<int,int>> bridge;


// 加一条有向边
void add(int u, int v)
{
    edge[++cnt].to = v;
    edge[cnt].nxt = h[u];
    h[u] = cnt;
}


// Tarjan 求桥
// u       ：当前节点
// in_edge ：我是通过哪条边来到 u 的
void tarjan(int u, int in_edge)
{
    dfn[u] = low[u] = ++timer;//dfs顺序

    for(int i = h[u]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;

        // 跳过来时那条边的反向边
        if(i == (in_edge ^ 1))//异或
            continue;


        // v 还没有访问过
        if(!dfn[v])
        {
            tarjan(v, i);

            // v 的子树能回到哪里
            low[u] = min(low[u], low[v]);

            // v 的整棵子树回不到 u 或 u 的祖先
            // 那么 u-v 就是桥
            if(low[v] > dfn[u])
            {
                bridge.push_back({
                    min(u, v),
                    max(u, v)
                });
            }
        }

        // v 已经访问过
        // 说明发现了一条可以绕回去的边
        else
        {
            low[u] = min(low[u], dfn[v]);
        }
    }
}


int main()
{
    int n, m;
    scanf("%d%d", &n, &m);

    for(int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);

        // 无向图，要建两条边
        add(u, v);
        add(v, u);
    }


    // 原图不一定连通
    // 每个连通块都要跑一次 Tarjan
    for(int i = 1; i <= n; i++)
    {
        if(!dfn[i])
            tarjan(i, 0);
    }


    // P1656 要按编号排序输出
    sort(bridge.begin(), bridge.end());


    for(auto p : bridge)
    {
        printf("%d %d\n", p.first, p.second);
    }

    return 0;
}