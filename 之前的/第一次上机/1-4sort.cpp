#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>   // std::greater

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> A(n);
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    int s, m, t;
    cin >> s >> m >> t;
    // 保证: 1 ≤ s ≤ m ≤ t ≤ n

    // -------- 操作 1：A[s..m] 升序 --------
    sort(A.begin() + (s - 1),     // 起始迭代器
         A.begin() + m);          // 结束迭代器（不包含）

    for (int i = s - 1; i < m; i++) {
        cout << A[i] << " \n"[i == m - 1];
    }

    // -------- 操作 2：A[m..t] 降序 --------
    sort(A.begin() + (m - 1),     // 起始迭代器
         A.begin() + t,           // 结束迭代器（不包含）
         greater<int>());         // 降序比较器

    for (int i = m - 1; i < t; i++) {
        cout << A[i] << " \n"[i == t - 1];
    }

    return 0;
}