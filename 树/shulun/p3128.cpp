#include <bits/stdc++.h>
using namespace std;

const int N = 50005;
const int LOG = 17;   // 2^16 = 65536，够 5e4

vector<int> g[N];

int n, k;

int depth[N];
int fa[N][LOG + 1];

int diff[N];
int ans = 0;


// 预处理深度 + 倍增祖先
void dfs_lca(int u, int father)
{
    depth[u] = depth[father] + 1;

    fa[u][0] = father;

    for (int j = 1; j <= LOG; j++)
    {
        fa[u][j] = fa[ fa[u][j - 1] ][j - 1];
    }

    for (int v : g[u])
    {
        if (v == father)
            continue;

        dfs_lca(v, u);
    }
}


// 求 LCA
int lca(int x, int y)
{
    // 保证 x 更深
    if (depth[x] < depth[y])
        swap(x, y);

    // 先把 x 提到和 y 同一深度
    for (int j = LOG; j >= 0; j--)
    {
        if (depth[fa[x][j]] >= depth[y])
        {
            x = fa[x][j];
        }
    }

    // 如果已经相遇
    if (x == y)
        return x;

    // 一起往上跳
    for (int j = LOG; j >= 0; j--)
    {
        if (fa[x][j] != fa[y][j])
        {
            x = fa[x][j];
            y = fa[y][j];
        }
    }

    return fa[x][0];
}


// 从叶子往根累加差分
void dfs_sum(int u, int father)
{
    for (int v : g[u])
    {
        if (v == father)
            continue;

        dfs_sum(v, u);

        // 儿子的贡献向父亲汇总
        diff[u] += diff[v];
    }

    ans = max(ans, diff[u]);
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;

    // 读树
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;

        g[u].push_back(v);
        g[v].push_back(u);
    }

    // 以 1 为根
    depth[0] = 0;
    dfs_lca(1, 0);

    // k 条路径
    for (int i = 0; i < k; i++)
    {
        int u, v;
        cin >> u >> v;

        int w = lca(u, v);

        // 点差分
        diff[u]++;
        diff[v]++;
        diff[w]--;
        diff[fa[w][0]]--;
    }

    // 恢复每个点实际被经过多少次
    dfs_sum(1, 0);

    cout << ans << '\n';

    return 0;
}