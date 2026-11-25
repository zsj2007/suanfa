using ll = long long;

ll qpow(ll a, ll b, ll mod)
{
    a %= mod;
    if(a < 0) a += mod;

    ll res = 1 % mod;

    while(b > 0)
    {
        if(b & 1)
            res = res * a % mod;

        a = a * a % mod;
        b >>= 1;
    }

    return res;
}