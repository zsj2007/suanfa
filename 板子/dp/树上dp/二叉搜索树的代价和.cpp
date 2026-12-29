#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 505;
const ll INF = LLONG_MAX / 4;

int n;
ll p[N];        // 节点权值
ll sum[N];      // 前缀和
ll dp[N][N];    // 区间[l,r]的最小代价

int root[N][N]; // 区间[l,r]的最优根节点
int L[N], R[N]; // 每个节点的左右儿子


// 区间DP
void solve()
{
    // 计算前缀和
    for(int i = 1; i <= n; i++)
        sum[i] = sum[i-1] + p[i];

    // 空区间代价为0
    memset(dp, 0, sizeof(dp));

    // 1. 枚举区间长度
    for(int len = 1; len <= n; len++)
    {
        // 2. 枚举区间左端点
        for(int l = 1; l+len-1 <= n; l++)
        {
            int r = l+len-1;

            dp[l][r] = INF;

            // 当前区间的权值和
            ll w = sum[r]-sum[l-1];

            // 3. 枚举根节点
            for(int k = l; k <= r; k++)
            {
                ll temp = dp[l][k-1]
                        + dp[k+1][r]
                        + w;

                if(temp < dp[l][r])
                {
                    dp[l][r] = temp;
                    root[l][r] = k;
                }
            }
        }
    }
}


// 递归还原树结构
// 返回区间[l,r]的根节点编号
int build(int l, int r)
{
    // 空区间，没有节点
    if(l > r)
        return -1;

    // 当前区间的最优根节点
    int k = root[l][r];

    // 递归构造左右子树
    L[k] = build(l,k-1);
    R[k] = build(k+1,r);

    return k;
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    for(int i = 1; i <= n; i++)
        cin >> p[i];

    solve();

    // 还原整棵二叉搜索树
    build(1,n);

    // 输出最小代价
    cout << dp[1][n] << '\n';

    // 输出每个节点的左右儿子
    for(int i = 1; i <= n; i++)
        cout << L[i] << ' ' << R[i] << '\n';

    return 0;
}