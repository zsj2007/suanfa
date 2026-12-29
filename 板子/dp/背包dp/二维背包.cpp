#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 1005;
const int MOD = 1000000007;
const ll INF = 1LL << 60;

int n, V, U;
// n：物品数量或种类数
// V：第一种容量
// U：第二种容量

int w[N]; // 第一种资源消耗
int u[N]; // 第二种资源消耗
ll b[N];  // 物品价值

ll dp[N][N];


/*----------------------------------------
    1. 二维01背包：最大价值
    dp[v][j]：恰好消耗v、j的最大价值
    复杂度：O(nVU)
----------------------------------------*/

void bag01_max()
{
    for(int v = 0; v <= V; v++)
        fill(dp[v], dp[v]+U+1, -INF);

    dp[0][0] = 0;

    for(int i = 1; i <= n; i++)
        for(int v = V; v >= w[i]; v--)
            for(int j = U; j >= u[i]; j--)
                if(dp[v-w[i]][j-u[i]] != -INF)
                    dp[v][j] = max(dp[v][j],
                                   dp[v-w[i]][j-u[i]] + b[i]);
}


/*----------------------------------------
    2. 二维完全背包：最大价值
    每种物品可以无限使用
    复杂度：O(nVU)
----------------------------------------*/

void bagComplete_max()
{
    for(int v = 0; v <= V; v++)
        fill(dp[v], dp[v]+U+1, -INF);

    dp[0][0] = 0;

    for(int i = 1; i <= n; i++)
        for(int v = w[i]; v <= V; v++)
            for(int j = u[i]; j <= U; j++)
                if(dp[v-w[i]][j-u[i]] != -INF)
                    dp[v][j] = max(dp[v][j],
                                   dp[v-w[i]][j-u[i]] + b[i]);
}


/*----------------------------------------
    3. 二维01背包：组合方案数
    每个物品最多使用一次，不区分顺序
    复杂度：O(nVU)
----------------------------------------*/

void bag01_count()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++)
        for(int v = V; v >= w[i]; v--)
            for(int j = U; j >= u[i]; j--)
                dp[v][j] = (dp[v][j]
                          + dp[v-w[i]][j-u[i]]) % MOD;
}


/*----------------------------------------
    4. 二维完全背包：组合方案数
    每种物品可以无限使用，不区分顺序
    复杂度：O(nVU)
----------------------------------------*/

void bagComplete_count()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++)
        for(int v = w[i]; v <= V; v++)
            for(int j = u[i]; j <= U; j++)
                dp[v][j] = (dp[v][j]
                          + dp[v-w[i]][j-u[i]]) % MOD;
}


/*----------------------------------------
    5. 二维01背包：可达性
    dp[v][j]：是否能恰好消耗v、j
    复杂度：O(nVU)
----------------------------------------*/

void bag01_reach()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++)
        for(int v = V; v >= w[i]; v--)
            for(int j = U; j >= u[i]; j--)
                dp[v][j] = dp[v][j] ||
                           dp[v-w[i]][j-u[i]];
}


/*----------------------------------------
    6. 二维完全背包：可达性
    复杂度：O(nVU)
----------------------------------------*/

void bagComplete_reach()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++)
        for(int v = w[i]; v <= V; v++)
            for(int j = u[i]; j <= U; j++)
                dp[v][j] = dp[v][j] ||
                           dp[v-w[i]][j-u[i]];
}


/*----------------------------------------
    7. 二维完全背包：排列方案数
    每种物品无限使用，区分顺序

    容量在外层，物品在内层
    相当于枚举最后加入的物品

    复杂度：O(nVU)
----------------------------------------*/

void bagComplete_perm()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int v = 0; v <= V; v++)
        for(int j = 0; j <= U; j++)
            for(int i = 1; i <= n; i++)
                if(v >= w[i] && j >= u[i])
                    dp[v][j] = (dp[v][j]
                              + dp[v-w[i]][j-u[i]]) % MOD;
}


/*----------------------------------------
    8. 01背包：固定物品数量的排列数

    特殊条件：第二个容量就是物品数量
    即每种物品的第二种资源消耗均为1

    dp[v][j]：选择j个不同物品，
             总重量为v的排列数

    新物品可以插入原序列的j个位置
    复杂度：O(nVU)
----------------------------------------*/

void bag01_perm()
{
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 1; i <= n; i++)
        for(int v = V; v >= w[i]; v--)
            for(int j = U; j >= 1; j--)
                dp[v][j] = (dp[v][j]
                          + dp[v-w[i]][j-1] * j) % MOD;
}