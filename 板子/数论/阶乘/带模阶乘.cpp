#include<bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 1000005;
const ll MOD = 1000000007;

ll fac[N];    // fac[i] = i! % MOD
ll invfac[N]; // invfac[i] = (i!)^(-1) % MOD

// 快速幂：a^b % MOD
ll qpow(ll a, ll b)
{
    a %= MOD;
    ll res = 1;

    while(b)
    {
        if(b & 1)
            res = res * a % MOD;

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

// 模逆元：要求 a 不为 MOD 的倍数
ll inv(ll a)
{
    return qpow(a, MOD-2);
}

// 预处理 0~n 的阶乘和阶乘逆元
void init(int n)
{
    fac[0] = 1;

    // 正序求阶乘
    for(int i = 1; i <= n; i++)
    {
        fac[i] = fac[i-1] * i % MOD;
    }

    // 只使用一次快速幂
    invfac[n] = inv(fac[n]);

    // 倒序求所有阶乘逆元
    for(int i = n; i >= 1; i--)
    {
        invfac[i-1] = invfac[i] * i % MOD;
    }
}

// 排列数 A(n,m)
ll A(int n, int m)
{
    if(m < 0 || m > n)
        return 0;

    return fac[n] * invfac[n-m] % MOD;
}

// 组合数 C(n,m)
ll C(int n, int m)
{
    if(m < 0 || m > n)
        return 0;

    return fac[n] * invfac[m] % MOD
                  * invfac[n-m] % MOD;
}