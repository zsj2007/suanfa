#include <bits/stdc++.h>
using namespace std;

#define int long long
const int M = 200005;
const long long INF = 4e18;

int spf[M];

void init()
{
    for(int i = 1; i < M; i++)
        spf[i] = i;

    for(int i = 2; i * i < M; i++)
    {
        if(spf[i] == i)
        {
            for(int j = i * i; j < M; j += i)
            {
                if(spf[j] == j)
                    spf[j] = i;
            }
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int T;
    cin >> T;

    while(T--)
    {
        int n, k;
        cin >> n >> k;

        vector<int> a(n);

        for(auto &x : a)
            cin >> x;

        vector<long long> dp(n + 1, 0);

        for(int x = k + 1; x <= n; x++)
        {
            dp[x] = INF;

            int tmp = x;

            while(tmp > 1)
            {
                int p = spf[tmp];

                dp[x] = min(dp[x],
                            1 + p * dp[x / p]);

                while(tmp % p == 0)
                    tmp /= p;
            }
        }

        long long ans = 0;

        for(int x : a)
            ans += dp[x];

        cout << ans << '\n';
    }

    return 0;
}