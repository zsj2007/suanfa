#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // pair<数值, 原始下标>
    vector<pair<long long, int>> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    // 按数值升序，数值相同按下标升序（pair 默认就是这样）
    sort(a.begin(), a.end());

    // 提取数值序列，用于二分查找
    vector<long long> vals(n);
    for (int i = 0; i < n; i++) vals[i] = a[i].first;

    for (int i = 0; i < q; i++) {
        long long x;
        cin >> x;

        // C++ STL 自带 lower_bound 和 upper_bound
        int l = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
        int r = upper_bound(vals.begin(), vals.end(), x) - vals.begin();

        if (l == r) {
            cout << "-1 0\n";
        } else {
            // a[l].second 就是第一个出现的位置（因为同数值按 index 排）
            cout << a[l].second << " " << r - l << "\n";
        }
    }

    return 0;
}