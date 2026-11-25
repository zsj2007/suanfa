using ll = long long;

// 计算 (a+b)%mod
// 要求 0<=a,b<mod
ll add_mod(ll a, ll b, ll mod)
{
    if(a >= mod - b)
        return a - (mod - b);

    return a + b;
}

// 龟速乘
ll mul_mod(ll a, ll b, ll mod)
{
    a %= mod;
    b %= mod;

    if(a < 0) a += mod;
    if(b < 0) b += mod;

    ll res = 0;

    while(b > 0)
    {
        if(b & 1)
            res = add_mod(res, a, mod);

        a = add_mod(a, a, mod);
        b >>= 1;
    }

    return res;
}