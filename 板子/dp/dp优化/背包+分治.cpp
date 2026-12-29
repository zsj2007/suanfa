#include<bits/stdc++.h>
using namespace std;

const int N = 40005;
const int M = 200005;
const int C = 200;

int n, m;
int w[N], f[N];      // 物品价值、重量
int dp[N][C+1];
int ans[M];

struct Query
{
    int l, r, q;
    int id;         // 原始询问编号
};

Query a[M];

// [l,r]：当前物品区间
// [L,R]：当前询问区间（左右均包含）
void solve(int l, int r, int L, int R)
{
    // 没有询问
    if(L > R)
        return;

    // 只剩一个物品，直接回答
    if(l == r)
    {
        for(int i=L; i<=R; i++)
            ans[a[i].id] = (a[i].q >= f[l] ? w[l] : 0);

        return;
    }

    int mid = (l+r)/2;

    // ================ 1. 询问分组 ================

    // 将完全位于左侧的询问移到前面
    int p = L;

    for(int i=L; i<=R; i++)
    {
        if(a[i].r <= mid)
        {
            swap(a[i], a[p]);
            p++;
        }
    }

    // 将完全位于右侧的询问移到中间
    int t = p;

    for(int i=p; i<=R; i++)
    {
        if(a[i].l > mid)
        {
            swap(a[i], a[t]);
            t++;
        }
    }

    // [L,p-1]：左侧询问
    // [p,t-1]：右侧询问
    // [t,R]  ：跨越中点的询问


    // ================ 2. 正反向背包 ================

    if(t <= R)
    {
        int d[C+1] = {0};

        // 反向01背包
        // dp[i][j]：区间[i,mid]容量不超过j的最大价值
        for(int i=mid; i>=l; i--)
        {
            for(int j=C; j>=f[i]; j--)
            {
                d[j] = max(d[j], d[j-f[i]]+w[i]);
            }

            // 保存当前区间的背包结果
            for(int j=0; j<=C; j++)
                dp[i][j] = d[j];
        }

        fill(d, d+C+1, 0);

        // 正向01背包
        // dp[i][j]：区间[mid+1,i]容量不超过j的最大价值
        for(int i=mid+1; i<=r; i++)
        {
            for(int j=C; j>=f[i]; j--)
            {
                d[j] = max(d[j], d[j-f[i]]+w[i]);
            }

            for(int j=0; j<=C; j++)
                dp[i][j] = d[j];
        }


        // ================ 3. 回答跨中点询问 ================

        for(int i=t; i<=R; i++)
        {
            int x = a[i].l;
            int y = a[i].r;
            int q = a[i].q;
            int id = a[i].id;

            // 枚举左背包容量j，右背包容量q-j
            for(int j=0; j<=q; j++)
            {
                ans[id] = max(ans[id],
                              dp[x][j]+dp[y][q-j]);
            }
        }
    }


    // ================ 4. 递归处理剩余询问 ================

    solve(l, mid, L, p-1);
    solve(mid+1, r, p, t-1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for(int i=1; i<=n; i++)
        cin >> w[i];

    for(int i=1; i<=n; i++)
        cin >> f[i];

    // 离线读入所有询问
    for(int i=1; i<=m; i++)
    {
        cin >> a[i].l >> a[i].r >> a[i].q;
        a[i].id = i;
    }

    solve(1, n, 1, m);

    // 恢复原始询问顺序
    for(int i=1; i<=m; i++)
        cout << ans[i] << '\n';

    return 0;
}