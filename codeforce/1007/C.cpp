#include <bits/stdc++.h>
using namespace std;

#define M 200005

int num[M];
long long s[M];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while(t--)
    {
        int n;
        cin >> n;

        for(int i = 1; i <= n; i++)
            cin >> num[i];

        unordered_map<long long, long long> cnt;

        long long ans = 0;

        for(int i = 1; i <= n - 4; i++)
        {
            s[i] = 1LL * num[i] + num[i + 2] -num[i + 4];

            ans += cnt[s[i]];
            if(i >= 3 && s[i - 2] == s[i])
                ans--;
            if(i >= 5 && s[i - 4] == s[i])
                ans--;
            cnt[s[i]]++;
        }
        cout << ans << '\n';
    }

    return 0;
}