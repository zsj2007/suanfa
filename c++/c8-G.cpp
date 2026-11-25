#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();

    vector<char> mn(n + 1);
    mn[n] = char('Z' + 1);

    for (int i = n - 1; i >= 0; i--) {
        mn[i] = min(s[i], mn[i + 1]);
    }

    vector<char> st;
    st.reserve(n);

    string ans;
    ans.reserve(n);

    for (int i = 0; i < n; i++) {
        st.push_back(s[i]);

        while (!st.empty() && st.back() <= mn[i + 1]) {
            ans.push_back(st.back());
            st.pop_back();
        }
    }

    cout << ans << '\n';

    return 0;
}