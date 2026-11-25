#include <bits/stdc++.h>
using namespace std;

#define M 3000005
#define INF 0x3f3f3f3f3f3f3f3fLL

struct Edge
{
    int to;
    int nxt;
    int val;
} edge[M];

int h[M];
int cnt_edge = 0;

long long dis[M];
bool vis[M];

int n, m, k, s, t;

void add(int u, int v, int w)
{
    cnt_edge++;
    edge[cnt_edge].to = v;
    edge[cnt_edge].val = w;
    edge[cnt_edge].nxt = h[u];
    h[u] = cnt_edge;
}

// 原图节点 u 在第 layer 层的编号
int id(int u, int layer)
{
    return layer * n + u;
}

struct Node
{
    int u;
    long long d;

    bool operator < (const Node &x) const
    {
        return d > x.d;
    }
};

void dijkstra(int start)
{
    memset(dis, 0x3f, sizeof(dis));

    priority_queue<Node> q;

    dis[start] = 0;
    q.push({start, 0});

    while(!q.empty())
    {
        Node now = q.top();
        q.pop();

        int u = now.u;

        if(vis[u])
            continue;

        vis[u] = true;

        for(int i = h[u]; i; i = edge[i].nxt)
        {
            int v = edge[i].to;
            int w = edge[i].val;

            if(dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                q.push({v, dis[v]});
            }
        }
    }
}

int main()
{
    scanf("%d%d%d%d%d", &n, &m, &k, &s, &t);

    // 输入是 0 ~ n-1
    // 转成 1 ~ n
    s++;
    t++;

    for(int i = 0; i < m; i++)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);

        u++;
        v++;

        // 每一层都有正常边
        for(int layer = 0; layer <= k; layer++)
        {
            add(id(u, layer), id(v, layer), w);
            add(id(v, layer), id(u, layer), w);
        }

        // 使用一次免费机会：
        // 从第 layer 层走到第 layer+1 层，费用为 0
        for(int layer = 0; layer < k; layer++)
        {
            add(id(u, layer), id(v, layer + 1), 0);
            add(id(v, layer), id(u, layer + 1), 0);
        }
    }

    dijkstra(id(s, 0));

    long long ans = INF;

    // 最多使用 k 次，所以可能用了 0~k 次
    for(int layer = 0; layer <= k; layer++)
    {
        ans = min(ans, dis[id(t, layer)]);
    }

    printf("%lld\n", ans);

    return 0;
}