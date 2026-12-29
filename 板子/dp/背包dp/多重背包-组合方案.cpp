


#include<bits/stdc++.h>
using namespace std;

const int N = 10000;
const int MOD = 1000000000;

int dp[N+1];
int c[N+1];//每个物品的数量上限
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    dp[0] = 1;
 


for(int w = 1; w <= N; w += 2)
{
    for(int j = N; j >= w; j--)
    {
        // 选择一次
        dp[j] = (dp[j] + dp[j-w]) % MOD;

        // 选择两次
        if(j >= 2*w)
            dp[j] = (dp[j] + dp[j-2*w]) % MOD;
    }
}

    int T, n;
    cin >> T;

    while(T--)
    {
       cin >> n;
        cout << dp[n] << '\n';
    }

    return 0;
}


//多重背包，每个物品选取上限c[i]
dp[0] = 1;

for(int i = 1; i <= n; i++)
{
    for(int j = V; j >= w[i]; j--)
    {
        for(int k = 1; k <= c[i] && k*w[i] <= j; k++)
        {
            dp[j] = (dp[j] + dp[j-k*w[i]]) % MOD;
        }
    }
}