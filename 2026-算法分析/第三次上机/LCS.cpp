#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
int f[N][N]; 
int g[N][N]; 
void solve() {
    string a, b;
    cin >> a >> b;

    int n = a.size();
    int m = b.size();

    a = " " + a;
    b = " " + b;

    int ans = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            if (a[i] == b[j]) {
                f[i][j] = f[i-1][j-1] + 1;
                g[i][j] = g[i-1][j-1] + 1;
            }
            else {
                f[i][j] = 0;
                g[i][j] = max(g[i-1][j], g[i][j-1]);
            }

            ans = max(ans, f[i][j]);
        }
    }

    cout << ans << " " << g[n][m] << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        solve();
    }

    return 0;
}