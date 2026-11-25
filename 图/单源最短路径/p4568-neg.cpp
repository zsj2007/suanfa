#include <bits/stdc++.h>
using namespace std;

#define N 10005
#define M 100005
#define K 15
#define INF 0x3f3f3f3f3f3f3f3fLL

struct Edge
{
    int to;
    int nxt;
    int val;
} edge[M * 2];

int h[N];
int cnt_edge = 0;

int n, m, k, s, t;

long long dis[N][K];

void add(int u, int v, int w)
{
    cnt_edge++;
    edge[cnt_edge].to = v;
    edge[cnt_edge].val = w;
    edge[cnt_edge].nxt = h[u];
    h[u] = cnt_edge;
}

struct Node
{
    int u;
    int cnt;        // 已经用了多少次免费
    long long d;

    bool operator < (const Node &x) const
    {
        return d > x.d;
    }
};

void dijkstra()
{
    memset(dis, 0x3f, sizeof(dis));

    priority_queue<Node> q;

    dis[s][0] = 0;
    q.push({s, 0, 0});

    while(!q.empty())
    {
        Node now = q.top();
        q.pop();

        int u = now.u;
        int used = now.cnt;

        // 过期状态
        if(now.d != dis[u][used])
            continue;

        for(int i = h[u]; i; i = edge[i].nxt)
        {
            int v = edge[i].to;
            int w = edge[i].val;

            /*
             * 情况1：
             * 正常走这条边
             *
             * (u, used)
             *      |
             *      | w
             *      ↓
             * (v, used)
             */
            if(dis[v][used] > dis[u][used] + w)
            {
                dis[v][used] = dis[u][used] + w;

                q.push({
                    v,
                    used,
                    dis[v][used]
                });
            }

            /*
             * 情况2：
             * 把这条边免费掉
             *
             * (u, used)
             *      |
             *      | 0
             *      ↓
             * (v, used+1)
             */
            if(used < k && dis[v][used + 1] > dis[u][used])
            {
                dis[v][used + 1] = dis[u][used];

                q.push({
                    v,
                    used + 1,
                    dis[v][used + 1]
                });
            }
        }
    }
}
/*vis
while(!q.empty())
{
    Node now = q.top();
    q.pop();

    int u = now.u;
    int used = now.cnt;

    if(vis[u][used])
        continue;

    vis[u][used] = true;

    for(int i = h[u]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;
        int w = edge[i].val;

        if(dis[v][used] > dis[u][used] + w)
        {
            dis[v][used] = dis[u][used] + w;
            q.push({v, used, dis[v][used]});
        }

        if(used < k && dis[v][used + 1] > dis[u][used])
        {
            dis[v][used + 1] = dis[u][used];
            q.push({v, used + 1, dis[v][used + 1]});
        }
    }
}
*/
int main()
{
    scanf("%d%d%d%d%d", &n, &m, &k, &s, &t);

    // P4568 节点编号为 0~n-1
    // 这里直接使用，不需要 +1

    for(int i = 0; i < m; i++)
    {
        int u, v, w;

        scanf("%d%d%d", &u, &v, &w);

        add(u, v, w);
        add(v, u, w);
    }

    dijkstra();

    long long ans = INF;

    for(int used = 0; used <= k; used++)
    {
        ans = min(ans, dis[t][used]);
    }

    printf("%lld\n", ans);

    return 0;
}