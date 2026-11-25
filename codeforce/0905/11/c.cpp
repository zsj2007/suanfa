#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while(T--)
    {
        int n;
        string s;
        cin >> n >> s;

        vector<array<int, 2>> dp(n);
        vector<int> pre1(n);

        for(int i = 0; i < n; i++)
            dp[i][0] = dp[i][1] = INF;

        pre1[0] = (s[0] == '1');

        for(int i = 1; i < n; i++)
            pre1[i] = pre1[i - 1] || (s[i] == '1');

        if(s[0] == '0')
            dp[0][0] = 0;
        else
            dp[0][1] = 0;

        for(int i = 1; i < n; i++)
        {
            if(dp[i - 1][0] != INF)
                dp[i][0] = dp[i - 1][0] + (s[i] == '1');

            if(dp[i - 1][1] != INF)
                dp[i][1] = dp[i - 1][1] + (s[i] == '0');

            if(dp[i - 1][0] != INF)
            {
                if(s[i] == '1')
                    dp[i][1] = min(dp[i][1], dp[i - 1][0]);
                else if(pre1[i - 1])
                    dp[i][1] = min(dp[i][1], dp[i - 1][0] + 1);
            }
        }

        cout << min(dp[n - 1][0], dp[n - 1][1]) << '\n';
    }

    return 0;
}