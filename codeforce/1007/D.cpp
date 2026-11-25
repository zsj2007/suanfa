#include <bits/stdc++.h>
using namespace std;

#define M 200005
#define ll long long

struct Node {
    ll sum;
    ll d;
};

Node node[M];

int n;
ll k;

bool check(ll x)
{
    ll used = 0;

    for(int i = 1; i <= n; i++)
    {
        ll s = node[i].sum;
        ll d = node[i].d;

        // 当前已经达到目标
        if(s >= x)
            continue;

        // 三个数全相等，无法增长
        if(d == -1)
            return false;

        // 达到目标需要的操作次数
        ll cost = x - s + 2 * d;

        if(cost > k - used)
            return false;

        used += cost;
    }

    return true;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--)
    {
        cin >> n >> k;

        ll mn = LLONG_MAX;

        for(int i = 1; i <= n; i++)
        {
            ll a, b, c;
            cin >> a >> b >> c;

            node[i].sum = a + b + c;

            mn = min(mn, node[i].sum);

            if(a == b && b == c)
            {
                node[i].d = -1;
            }
            else if(a > b || a > c || b > c)
            {
                node[i].d = 0;
            }
            else
            {
                node[i].d = min(b - a, c - b) + 1;
            }
        }

        // 二分答案
        ll l = mn;
        ll r = mn + k + 1;

        while(l + 1 < r)
        {
            ll mid = l + (r - l) / 2;

            if(check(mid))
                l = mid;
            else
                r = mid;
        }

        cout << l << '\n';
    }

    return 0;
}