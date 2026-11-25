#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while(T--)
    {
        int n;
        cin >> n;

        vector<pair<ll,ll>> a;
        ll cnt0 = 0;
        ll sum = 0;
        ll M = 0;

        for(int i = 0; i < n; i++)
        {
            ll x, c;
            cin >> x >> c;

            sum += c;
            M = max(M, x);

            if(x == 0)
                cnt0 = c;
            else
                a.push_back({x, c});
        }

        sort(a.begin(), a.end());

        auto mul2 = [&](ll q, ll d) -> ll
        {
            if(d <= 0)
                return q;

            if(d >= 63)
                return sum + 1;

            if(q > (sum >> d))
                return sum + 1;

            return q << d;
        };

        auto check = [&](ll X) -> bool
        {
            if(X <= M)
                return true;

            ll q = 1;
            ll extra = 0;
            ll cur = X - 1;

            for(int i = (int)a.size() - 1; i >= 0; i--)
            {
                ll x = a[i].first;
                ll c = a[i].second;

                if(x > cur)
                    continue;

                ll gap = cur - x;

                q = mul2(q, gap);

                if(q > sum)
                    return false;

                if(c >= q)
                {
                    extra += c - q;
                }
                else
                {
                    q = 2 * q - c;

                    if(q > sum)
                        return false;
                }

                cur = x - 1;
            }

            q = mul2(q, cur);

            if(q > sum)
                return false;

            return cnt0 + extra >= q;
        };

        ll l = M;
        ll r = max(M, sum);

        while(l < r)
        {
            ll mid = l + (r - l + 1) / 2;

            if(check(mid))
                l = mid;
            else
                r = mid - 1;
        }

        cout << l << '\n';
    }

    return 0;
}