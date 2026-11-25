#include <bits/stdc++.h>
using namespace std;

int t, n;
vector<int> num;

bool check(int a, int b, unordered_map<int, int> cnt) {
    if (--cnt[a] < 0 || --cnt[b] < 0)
        return false;

    for (int i = 2; i < n; i++) {
        int c = abs(a - b);

        if (cnt[c] == 0)
            return false;

        cnt[c]--;
        a = b;
        b = c;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;
    while (t--) {
        cin >> n;
        num.resize(n);

        unordered_map<int, int> cnt;
        int mx = 0;

        for (int i = 0; i < n; i++) {
            cin >> num[i];
            cnt[num[i]]++;
            mx = max(mx, num[i]);
        }

        bool flag = false;

        for (auto [x, c] : cnt) {
            if (check(mx, x, cnt)) {
                flag = true;
                break;
            }
        }

        cout << (flag ? "Yes" : "No") << '\n';
    }

    return 0;
}