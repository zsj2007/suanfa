#include <bits/stdc++.h>
using namespace std;

#define M 305

struct Edge
{
    int to;   // 这条边连向哪个点
    int w;    // 这条边的权值
};

vector<Edge> g[M];

int n;
long long S;

// --------------------------------------------------
// 求直径时使用
// --------------------------------------------------

int far_node;             // 当前找到的最远点
long long far_dist;       // 当前最远距离

int fa[M];                // 第二次 DFS 时记录父节点
long long dis[M];         // 从直径端点 A 到每个点的距离

// --------------------------------------------------
// 直径相关
// --------------------------------------------------

vector<int> path;         // 按 A -> B 顺序存直径上的节点
bool on_path[M];          // 某个节点是否在直径上

long long d[M];           // d[i]：A 到 path[i] 的距离
long long h[M];           // h[i]：path[i] 往直径外走的最大距离


// ==================================================
// 第一次 DFS：
// 从任意节点出发，寻找最远点 A
// ==================================================
void dfs_find(int u, int father, long long now)
{
    if(now > far_dist)
    {
        far_dist = now;
        far_node = u;
    }

    for(auto e : g[u])
    {
        int v = e.to;
        int w = e.w;

        if(v == father)
            continue;

        dfs_find(v, u, now + w);
    }
}


// ==================================================
// 第二次 DFS：
// 从 A 出发找最远点 B
//
// 同时：
// 1. fa[v] 记录父节点
// 2. dis[v] 记录 A -> v 的距离
//
// 这样最后可以从 B 一路 fa[] 倒推回 A，恢复直径。
// ==================================================
void dfs_find2(int u, int father, long long now)
{
    fa[u] = father;
    dis[u] = now;

    if(now > far_dist)
    {
        far_dist = now;
        far_node = u;
    }

    for(auto e : g[u])
    {
        int v = e.to;
        int w = e.w;

        if(v == father)
            continue;

        dfs_find2(v, u, now + w);
    }
}


// ==================================================
// 从一个直径节点 u 出发，
// 只往“直径之外”搜索。
//
// 求这个直径节点挂出去的树枝最大深度。
// ==================================================
void dfs_branch(int u, int father, long long now, long long &mx)
{
    mx = max(mx, now);

    for(auto e : g[u])
    {
        int v = e.to;
        int w = e.w;

        if(v == father)
            continue;

        // 不能沿着直径继续走
        if(on_path[v])
            continue;

        dfs_branch(v, u, now + w, mx);
    }
}


int main()
{
    cin >> n >> S;

    for(int i = 1; i < n; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }


    // ==================================================
    // 第一步：求树的直径
    //
    // 随便从 1 出发
    // 找到最远点 A
    // ==================================================

    far_dist = -1;
    far_node = 1;

    dfs_find(1, 0, 0);

    int A = far_node;


    // ==================================================
    // 再从 A 出发
    // 找到最远点 B
    //
    // A -> B 就是一条直径
    // ==================================================

    far_dist = -1;
    far_node = A;

    dfs_find2(A, 0, 0);

    int B = far_node;

    // 此时：
    // far_dist = 直径长度
    long long diameter = far_dist;


    // ==================================================
    // 第二步：恢复直径上的所有节点
    //
    // 第二次 DFS 是以 A 为根，
    // 所以：
    //
    // B -> fa[B] -> fa[fa[B]] -> ... -> A
    //
    // 就是整条直径
    // ==================================================

    int x = B;

    while(x != 0)
    {
        path.push_back(x);

        if(x == A)
            break;

        x = fa[x];
    }

    // 当前顺序是：
    // B -> ... -> A
    //
    // 翻转以后：
    // A -> ... -> B

    reverse(path.begin(), path.end());


    // 标记直径上的节点
    for(int u : path)
        on_path[u] = true;


    // ==================================================
    // 第三步：
    // 把直径看成一个数组
    //
    // path[i]：直径上的第 i 个点
    // d[i]：A 到这个点的距离
    // ==================================================

    int m = path.size();

    for(int i = 0; i < m; i++)
    {
        d[i] = dis[path[i]];
    }


    // ==================================================
    // 对每个直径节点，计算它向直径外伸出去的最大树枝长度
    //
    //          *
    //          |
    //          | h[i]
    //          |
    // A --- path[i] --- B
    //
    // ==================================================

    for(int i = 0; i < m; i++)
    {
        long long mx = 0;

        dfs_branch(path[i], 0, 0, mx);

        h[i] = mx;
    }


    // ==================================================
    // 第四步：枚举核
    //
    // 在直径上选一段：
    //
    // A -------- L =============== R -------- B
    //                 核
    //
    // 其中：
    //
    // d[R] - d[L] <= S
    //
    //
    // 对于这个核，其偏心距来源只有三种：
    //
    // 1. 左边：
    //
    //      A -> L
    //
    //      距离 = d[L]
    //
    //
    // 2. 右边：
    //
    //      R -> B
    //
    //      距离 = diameter - d[R]
    //
    //
    // 3. 核内部各点挂出去的树枝：
    //
    //      max(h[L...R])
    //
    //
    // 所以：
    //
    // eccentricity =
    //
    // max(
    //      d[L],
    //      diameter - d[R],
    //      max(h[L...R])
    // )
    //
    // ==================================================

    long long ans = (1LL << 60);

    for(int l = 0; l < m; l++)
    {
        // 当前 [l,r] 内最大的树枝深度
        long long max_branch = 0;

        for(int r = l; r < m; r++)
        {
            // 核的长度已经超过 S
            //
            // 因为 r 再往右，只会更长，
            // 所以后面都不用看了。
            if(d[r] - d[l] > S)
                break;


            // 把 path[r] 的树枝加入当前区间
            max_branch = max(max_branch, h[r]);


            // -------------------------------
            // 当前核 [l,r] 的偏心距
            // -------------------------------

            long long left_part = d[l];

            long long right_part =
                diameter - d[r];

            long long branch_part =
                max_branch;


            long long now =
                max({
                    left_part,
                    right_part,
                    branch_part
                });


            ans = min(ans, now);
        }
    }


    cout << ans << endl;

    return 0;
}