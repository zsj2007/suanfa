#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

const int N = 1000005;
const ull P = 131;

ull h[N], p[N];

// 初始化
void init(const string &s) {
    int n = s.size() - 1;

    h[0] = 0;
    p[0] = 1;

    for (int i = 1; i <= n; i++) {
        h[i] = h[i - 1] * P + s[i];
        p[i] = p[i - 1] * P;
    }
}

// 查询子串[l, r]的哈希值
ull get(int l, int r) {
    return h[r] - h[l - 1] * p[r - l + 1];
}
// 判断两个子串是否相等
bool equal(int l1, int r1, int l2, int r2) {
    if (r1 - l1 != r2 - l2)
        return false;

    return get(l1, r1) == get(l2, r2);
}

int main() {
    string s;
    cin >> s;

    s = " " + s; // 转换成1下标
    init(s);

    int q;
    cin >> q;

    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;

        if (equal(l1, r1, l2, r2))
            cout << "Yes\n";
        else
            cout << "No\n";
    }

    return 0;
}