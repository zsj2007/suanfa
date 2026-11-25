#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>

typedef long long ll;

ll max_factor;

struct BigIntegerFactor {
    const static int N = 1000007;
    ll prime[N], p[N], fac[N], sz, cnt;

    inline ll mul(ll a, ll b, ll mod) {
        if (mod < 1000000000)
            return a * b % mod;
        return (a * b - (ll)((long double)a / mod * b + 1e-8) * mod + mod) % mod;
    }

    void init(int maxn) {
        int tot = 0;
        sz = maxn - 1;
        for (int i = 1; i <= sz; ++i) p[i] = i;
        for (int i = 2; i <= sz; ++i) {
            if (p[i] == i)
                prime[tot++] = i;
            for (int j = 0; j < tot && 1ll * i * prime[j] <= sz; ++j) {
                p[i * prime[j]] = prime[j];
                if (i % prime[j] == 0)
                    break;
            }
        }
    }

    ll qpow(ll a, ll x, ll mod) {
        ll res = 1ll;
        while (x) {
            if (x & 1) res = mul(res, a, mod);
            a = mul(a, a, mod);
            x >>= 1;
        }
        return res;
    }

    bool check(ll a, ll n) {
        ll t = 0, u = n - 1;
        while (!(u & 1)) t++, u >>= 1;
        ll x = qpow(a, u, n), xx = 0;
        while (t--) {
            xx = mul(x, x, n);
            if (xx == 1 && x != 1 && x != n - 1)
                return false;
            x = xx;
        }
        return xx == 1;
    }

    bool miller(ll n, int k) {
        if (n == 2) return true;
        if (n < 2 || !(n & 1)) return false;
        if (n < sz) return p[n] == n;
        for (int i = 0; i < k; ++i) {
            if (!check(rand() % (n - 1) + 1, n))
                return false;
        }
        return true;
    }

    inline ll gcd(ll a, ll b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    inline ll Abs(ll x) {
        return x < 0 ? -x : x;
    }

    ll Pollard_rho(ll n) {
        ll s = 0, t = 0;
        ll c = rand() % (n - 1) + 1;
        ll v = 1, ed = 1;
        while (1) {
            for (int i = 1; i <= ed; ++i) {
                t = (mul(t, t, n) + c) % n;
                v = mul(v, Abs(t - s), n);
                if (i % 127 == 0) {
                    ll d = gcd(v, n);
                    if (d > 1) return d;
                }
            }
            ll d = gcd(v, n);
            if (d > 1) return d;
            s = t;
            v = 1;
            ed <<= 1;
        }
    }

    void getfactor(ll n) {
        if (n < sz) {
            while (n != 1)
                fac[cnt++] = p[n], n /= p[n];
            max_factor = std::max(max_factor, p[n]);
            return;
        }
        if (miller(n, 20)) {
            fac[cnt++] = n;
            max_factor = std::max(max_factor, n);
            return;
        }
        ll d = n;
        while (d >= n) d = Pollard_rho(n);
        getfactor(d);
        getfactor(n / d);
    }
};

// ==================== 主函数 ====================
int main() {
    BigIntegerFactor bf;
    bf.init(1000000);   // 筛到 100 万
    
    ll n;
    scanf("%lld", &n);
    
    bf.cnt = 0;         // 多组数据时重置
    max_factor = 0;
    
    bf.getfactor(n);
    
    // 输出结果
    printf("质因子分解结果：\n");
    // 需要先排序（fac[] 中是无序的）
    std::sort(bf.fac, bf.fac + bf.cnt);
    for (int i = 0; i < bf.cnt; ++i) {
        if (i == 0 || bf.fac[i] != bf.fac[i-1]) {
            int cnt = 1;
            for (int j = i + 1; j < bf.cnt && bf.fac[j] == bf.fac[i]; ++j) cnt++;
            printf("%lld^%d\n", bf.fac[i], cnt);
        }
    }
    
    return 0;
}
