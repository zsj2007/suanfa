/*#include<bits/stdc++.h>
using namespace std;
using ll=long long;
ll gcd(ll a,ll b)
{
    if(b==0)
    return a;
    return gcd(b,a%b);
}
bool is_prime(ll n)
{
    if(n<2)
    return false;
    for(ll i=2;i*i<=n;i++)
    {
        if(n%i==0)
        return false;
    }
    return true;
}
ll ans;
ll n,m;
int T;
int main()
{
    cin>>T;
    while(T--)
    {
        cin>>n>>m;
        ans=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=m;j++)
            {
                if(is_prime(gcd(i,j))==true)
                ans++;
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
*/
#include <iostream>
#include <algorithm>
using namespace std;

typedef long long ll;
const int MAXN = 1000010; // 够你用了

int mu[MAXN];
int sum_mu[MAXN];
bool vis[MAXN];
int prime[MAXN], cnt;

// 预处理：筛 mu + 求前缀和
void init(int n) {
    mu[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (!vis[i]) {
            prime[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && i * prime[j] <= n; j++) {
            vis[i * prime[j]] = 1;
            if (i % prime[j] == 0) {
                mu[i * prime[j]] = 0;
                break;
            }
            mu[i * prime[j]] = -mu[i];
        }
    }
    // 前缀和
    for (int i = 1; i <= n; i++)
        sum_mu[i] = sum_mu[i - 1] + mu[i];
}

// 求 1~n, 1~m 互质对数
ll solve(int n, int m) {
    ll ans = 0;
    int limit = min(n, m);
    for (int l = 1, r; l <= limit; l = r + 1) {
        r = min(n / (n / l), m / (m / l));
        ans += 1LL * (sum_mu[r] - sum_mu[l - 1]) * (n / l) * (m / l);
    }
    return ans;
}

int main() {
    init(1000000); // 预处理 1e6 够用
    
    int T;
    cin >> T; // 多组询问
    while (T--) {
        int n, m;
        cin >> n >> m;
        cout << solve(n, m) << endl;
    }
    return 0;
}

