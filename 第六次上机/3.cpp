#include <bits/stdc++.h>
using namespace std;

const int N=200000;
const int MOD=998244353;
const int G=3;

bool vis[N + 1];
vector<int> prime;
void init() {
    vis[0] = vis[1] = true;

    for (int i = 2; i <= N; i++) {
        if (!vis[i])
            prime.push_back(i);
        for (int p : prime) {
            if (1LL * i * p > N)
                break;
            vis[i*p]=true;
            if (i % p == 0)
                break;
        }
    }
}
int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1)
            res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }
    return res;
}

void ntt(vector<int>& a, bool inv) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        while (j& bit) {
            j^=bit;
            bit>>=1;
        }
        j^=bit;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wn = qpow(G, (MOD - 1) / len);
        if (inv)
            wn = qpow(wn, MOD - 2);
        for (int i = 0; i < n; i += len) {
            int w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = 1LL * w * a[i + j + len / 2] % MOD;

                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                w = 1LL * w * wn % MOD;
            }
        }
    }

    if (inv) {
        int invn = qpow(n, MOD - 2);

        for (int& x : a)
            x = 1LL * x * invn % MOD;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int len = 1;
    while (len <= 2 * N)
        len <<= 1;
    vector<int> a(len, 0);
    for (int p : prime)
        a[p] = 1;
    ntt(a, false);
    for (int& x : a)
        x = 1LL * x * x % MOD;
    ntt(a, true);
    int q, n;
    cin >> q;
    while (q--) {
        cin >> n;
        cout << a[n] << '\n';
    }
    return 0;
}