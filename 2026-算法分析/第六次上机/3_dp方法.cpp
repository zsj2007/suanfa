#include<bits/stdc++.h>
using namespace std;
const int N = 200005;

bool vis[N];       // vis[i] = true 表示不是质数
int prime[N];      // 存储质数
int cnt = 0;       // 质数数量

void sieve(int n)
{
    vis[0] = vis[1] = true;

    for(int i = 2; i <= n; i++)
    {
        if(!vis[i])
            prime[cnt++] = i;

        for(int j = 0; j < cnt && 1LL * i * prime[j] <= n; j++)
        {
            vis[i * prime[j]] = true;

            if(i % prime[j] == 0)
                break;
        }
    }
}

#include<bits/stdc++.h>
using namespace std;

const int MOD = 1000000000;
int dp[505][105];

int main()
{
    int n, k;
    cin >> n >> k;

    dp[0][0] = 1;

    // 遍历物品
    for(int w = 1; w <= n; w += 2)
    {
        // 遍历数字总和
        for(int j = w; j <= n; j++)
        {
            // 遍历数字数量
            for(int l = 1; l <= k; l++)
            {
                dp[j][l] = (dp[j][l] 
                          + dp[j-w][l-1]) % MOD;
            }
        }
    }

    cout << dp[n][k];
}