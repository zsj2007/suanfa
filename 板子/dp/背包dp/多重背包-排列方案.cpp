#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 1000000007;
const int MAXV = 1005; // 最大背包容量
const int MAXL = 1005; // 最大物品选择总数
const int MAXN = 1005; // 最大物品种类数

int n, V, L;
// n：物品种类数
// V：目标总重量
// L：允许统计的最大物品总数

int w[MAXN]; // 每种物品的重量
int c[MAXN]; // 每种物品的最大使用次数

ll fac[MAXL], invfac[MAXL];
ll dp[MAXV][MAXL];

// 快速幂
ll qpow(ll a, ll b)
{
    ll res = 1;
    while(b)
    {
        if(b & 1)
            res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

// 预处理阶乘和阶乘逆元
void init(int N)
{
    fac[0] = 1;
    for(int i = 1; i <= N; i++)
        fac[i] = fac[i-1] * i % MOD;

    invfac[N] = qpow(fac[N], MOD-2);

    for(int i = N; i >= 1; i--)
        invfac[i-1] = invfac[i] * i % MOD;
}

// 组合数 C(a,b)
ll C(int a, int b)
{
    if(b < 0 || b > a)
        return 0;

    return fac[a] * invfac[b] % MOD
                  * invfac[a-b] % MOD;
}

int main()
{
    cin >> n >> V >> L;

    for(int i = 1; i <= n; i++)
        cin >> w[i] >> c[i];

    init(L);

    dp[0][0] = 1;

    // 枚举物品
    for(int i = 1; i <= n; i++)
    {
        // 容量倒序，保证读取上一轮状态
        for(int v = V; v >= w[i]; v--)
        {
            // 枚举选择的物品总数
            for(int l = L; l >= 1; l--)
            {
                // 枚举当前物品的选择次数
                int limit = min({c[i], v/w[i], l});

                for(int k = 1; k <= limit; k++)
                {
                    dp[v][l] = (
                        dp[v][l] +
                        dp[v-k*w[i]][l-k] * C(l,k)
                    ) % MOD;
                }
            }
        }
    }

    // 恰好选择 L 个物品，凑出 V
    cout << dp[V][L] << '\n';

    // 不限制物品总数，凑出 V
    ll ans = 0;
    for(int l = 0; l <= L; l++)
        ans = (ans + dp[V][l]) % MOD;

    cout << ans << '\n';

    return 0;
}