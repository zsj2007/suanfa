#include <bits/stdc++.h>
using namespace std;

int dp[1005][1005];

int main() {
    string s;
    cin >> s;

    int n = s.size();

    for (int len = 2; len <= n; len++) {
        for (int l = 0; l + len <= n; l++) {
            int r = l + len - 1;

            if (s[l] == s[r]) {
                dp[l][r] = dp[l + 1][r - 1];
            } else {
                dp[l][r] = min(dp[l + 1][r],
                               dp[l][r - 1]) + 1;
            }
        }
    }

    cout << dp[0][n - 1];
    return 0;
}