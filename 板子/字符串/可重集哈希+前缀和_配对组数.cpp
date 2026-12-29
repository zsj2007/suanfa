#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

const int N = 2005;
const int MOD = 998244353;

ull h[N], pre[N];
int a[N];

int main() {
    int n;
    cin >> n;

    mt19937_64 rng(
        chrono::steady_clock::now().time_since_epoch().count()
    );

    // 给每种数字分配一个随机哈希值
    for (int i = 1; i <= n; i++)
        h[i] = rng();

    // 哈希前缀和
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        pre[i] = pre[i - 1] + h[a[i]];
    }

    long long ans = 0;

    for (int len = 1; len <= n; len++) {
        unordered_map<ull, int> cnt;
        cnt.reserve(n - len + 1);

        for (int l = 1; l + len - 1 <= n; l++) {
            int r = l + len - 1;

            ull hash = pre[r] - pre[l - 1];

            ans += cnt[hash];
            cnt[hash]++;
        }
    }

    cout << ans % MOD << '\n';
}