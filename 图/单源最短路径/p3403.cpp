/*#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long  a=2;
    a=a<<62;
    a--;
    cout<<a;
    return 0;
}*/
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = LLONG_MAX / 4;

int main()
{
    ll h;
    int x, y, z;

    cin >> h;
    cin >> x >> y >> z;

    // 从 1 楼开始，整体减 1
    // 于是变成从 0 开始，统计 [0, h-1]
    h--;

    // 为了让状态数尽量少，选最小的那个作为模数
    if (x > y) swap(x, y);
    if (x > z) swap(x, z);

    vector<ll> dis(x, INF);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > q;

    dis[0] = 0;
    q.push({0, 0});

    while (!q.empty())
    {
        auto [d, u] = q.top();
        q.pop();

        if (d != dis[u])//还是INF
            continue;

        // 使用 +y
        int v = (u + y) % x;

        if (dis[v] > dis[u] + y)
        {
            dis[v] = dis[u] + y;
            q.push({dis[v], v});
        }

        // 使用 +z
        v = (u + z) % x;

        if (dis[v] > dis[u] + z)
        {
            dis[v] = dis[u] + z;
            q.push({dis[v], v});
        }
    }

    ll ans = 0;

    for (int r = 0; r < x; r++)
    {
        if (dis[r] > h)
            continue;

        // dis[r], dis[r]+x, dis[r]+2x, ...
        ans += (h - dis[r]) / x + 1;
    }

    cout << ans << '\n';

    return 0;
}