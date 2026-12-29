#include<bits/stdc++.h>
using namespace std;

const int N = 10000;
const int MOD = 1000000000;

int dp[N+1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    dp[0] = 1;

    // 遍历物品：1、3、5、7……
    for(int w = 1; w <= N; w += 2)
    {
        // 遍历容量
        for(int j = w; j <= N; j++)
        {
            dp[j] = (dp[j] + dp[j-w]) % MOD;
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