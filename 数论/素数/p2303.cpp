/*#include<bits/stdc++.h>
using namespace std;
using ll=long long;
vector<ll>factor;
void get_factor(ll n)
{
    for(ll i=2;i*i<=n;i++)
    {
        if(n%i==0)
        {
            factor.push_back(i);
            while(n%i==0)
            n/=i;
        }
    }
    if(n>1)
    factor.push_back(n);
}
vector<ll>c;
void divide(ll n)
{
    for(ll i=0;i<factor.size();i++)
    {
        ll tmp=1;
        while(tmp*factor[i]<=n)
        {
            tmp*=factor[i];
        }
        c.push_back(tmp);
    }
}
ll eular(ll m)
{
    ll ans=m;
    for(ll i=0;i<factor.size();i++)
    {
        if(m>=factor[i])
        ans=ans/factor[i]*(factor[i]-1);
    }
    return ans;
}*/
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> primes, exps;
vector<ll> divisors;

void factorize(ll n) {
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            ll cnt = 0;
            while (n % i == 0) n /= i, cnt++;
            primes.push_back(i);
            exps.push_back(cnt);
        }
    }
    if (n > 1) {
        primes.push_back(n);
        exps.push_back(1);
    }
}

void dfs(int idx, ll cur) {
    if (idx == primes.size()) {
        divisors.push_back(cur);
        return;
    }
    ll p = primes[idx], pe = 1;
    for (int e = 0; e <= exps[idx]; e++) {
        dfs(idx + 1, cur * pe);
        pe *= p;
    }
}

ll phi(ll d) {
    ll res = d;
    for (int i = 0; i < primes.size(); i++) {
        if (d % primes[i] == 0)
            res = res / primes[i] * (primes[i] - 1);
    }
    return res;
}

int main() {
    ll n;
    cin >> n;
    factorize(n);
    dfs(0, 1);

    ll ans = 0;
    for (ll d : divisors)
        ans += (n / d) * phi(d);
    cout << ans << endl;
    return 0;
}