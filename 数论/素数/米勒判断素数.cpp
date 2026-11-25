#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef long long ll;

ll mul(ll a, ll b, ll mod)
{
    return (__int128)a * b % mod;
}

ll qpow(ll a, ll b, ll mod)
{
    ll res = 1;
    a %= mod;
    while(b)
    {
        if(b & 1)
            res = mul(res, a, mod);
        a = mul(a, a, mod);
        b >>= 1;
    }
    return res;
}

ll Rand()
{
    static ll x = 0;
    x += 1000003;
    if(x > 1000000007)
        x -= 1000000007;
    return x;
}

int Witness(ll a, ll n)
{
    ll t = 0, u = n - 1;
    while(!(u & 1))
    {
        u >>= 1;
        t++;
    }
    ll x = qpow(a, u, n);
    ll y;
    while(t--)
    {
        y = mul(x, x, n);
        if(y == 1 && x != 1 && x != n - 1)
            return 1;
        x = y;
    }
    return x != 1;
}

int MillerRabin(ll n, int s)
{
    if(n == 2 || n == 3 || n == 5)
        return 1;
    if(n % 2 == 0 || n % 3 == 0 || n % 5 == 0 || n == 1)
        return 0;

    srand((unsigned)time(NULL));
    while(s--)
    {
        ll a = Rand() % (n - 2) + 2;
        if(Witness(a, n))
            return 0;
    }
    return 1;
}

int main()
{
    ll n;
    printf("输入一个大数: ");
    scanf("%lld", &n);
    if(MillerRabin(n, 10))
        printf("是素数\n");
    else
        printf("不是素数\n");
    return 0;
}
