using ll = long long;

ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if(b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }

    ll x1, y1;
    ll d = exgcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - a / b * y1;

    return d;
}

//逆元
using ll = long long;

ll exgcd(ll a, ll b, ll &x, ll &y)
{
    if(b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }

    ll x1, y1;
    ll d = exgcd(b, a % b, x1, y1);

    x = y1;
    y = x1 - a / b * y1;

    return d;
}
//快速幂逆元
ll qpow(ll a, ll b, ll mod)
{
    ll res = 1;
    a %= mod;

    while(b)
    {
        if(b & 1)
            res = res * a % mod;

        a = a * a % mod;
        b >>= 1;
    }

    return res;
}

ll inv(ll a, ll mod)
{
    return qpow(a, mod - 2, mod);
}