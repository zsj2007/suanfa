#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; i++) cin >> a[i];

        vector<int> ones;
        int firstMinus = -1, lastMinus = -1;

        for (int i = 0; i < n; i++) {
            if (a[i] == 1) ones.push_back(i);
            if (a[i] == -1) {
                if (firstMinus == -1) firstMinus = i;
                lastMinus = i;
            }
        }

        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (a[i] == -1 ? 0 : a[i]);
        }

        int best = 0;
        int type = 0; // 0: 不需要额外变1, 1: 已有1的间隔, 2: 前缀, 3: 后缀, 4: 无原1时两个-1, 5: 无原1时一个-1
        int p1 = -1, p2 = -1;

        if (ones.empty()) {
            if (firstMinus != -1) {
                best = lastMinus - firstMinus + 1;
                type = (firstMinus == lastMinus ? 5 : 4);
                p1 = firstMinus;
                p2 = lastMinus;
            }
        } else {
            int firstOne = ones.front();
            int lastOne = ones.back();

            best = 1; // 至少有一个1，分数至少为1

            // 相邻原1的间隔
            if (ones.size() >= 2) {
                for (int i = 0; i + 1 < (int)ones.size(); i++) {
                    int val = ones[i + 1] - ones[i] + 1;
                    if (val > best) {
                        best = val;
                        type = 1;
                        p1 = ones[i];
                        p2 = ones[i + 1];
                    }
                }
            }

            // 前缀：最左边的-1 到 第一个1
            if (firstMinus != -1 && firstMinus < firstOne) {
                int val = firstOne - firstMinus + 1;
                if (val > best) {
                    best = val;
                    type = 2;
                    p1 = firstMinus;
                    p2 = firstOne;
                }
            }

            // 后缀：最后一个1 到 最右边的-1
            if (lastMinus != -1 && lastMinus > lastOne) {
                int val = lastMinus - lastOne + 1;
                if (val > best) {
                    best = val;
                    type = 3;
                    p1 = lastOne;
                    p2 = lastMinus;
                }
            }
        }

        // 根据选中的候选区间，把对应的 -1 改成 1
        if (type == 2) {
            ans[p1] = 1;
        } else if (type == 3) {
            ans[p2] = 1;
        } else if (type == 4) {
            ans[p1] = 1;
            ans[p2] = 1;
        } else if (type == 5) {
            ans[p1] = 1;
        }

        for (int i = 0; i < n; i++) {
            cout << ans[i] << (i == n - 1 ? '\n' : ' ');
        }
    }

    return 0;
}