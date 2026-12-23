#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

struct Line {
    i128 k, b;

    // 计算直线在 x 处的函数值
    i128 f(i128 x) const {
        return k * x + b;
    }
};

// 判断中间直线 l2 是否无用
bool check(Line l1, Line l2, Line l3) {
    return (l2.b - l1.b) * (l2.k - l3.k)
        >= (l3.b - l2.b) * (l1.k - l2.k);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll L;
    cin >> n >> L;

    deque<Line> q;
    q.push_back({0, 0});

    i128 A = 0, dp = 0;

    for (int i = 1; i <= n; i++) {
        ll c;
        cin >> c;

        A += c + 1;
        i128 x = A - L - 1;

        // 1. 队首弹出，寻找当前最优直线
        while (q.size() >= 2 && q[0].f(x) >= q[1].f(x)) {
            q.pop_front();
        }

        // 2. 计算 dp[i]
        dp = x * x + q.front().f(x);

        // 3. 构造新的直线
        Line cur = {-2 * A, dp + A * A};

        // 4. 队尾弹出，删除永远无用的直线
        while (q.size() >= 2 &&
               check(q[q.size() - 2], q.back(), cur)) {
            q.pop_back();
        }

        // 5. 新直线入队
        q.push_back(cur);
    }

    cout << (ll)dp << '\n';

    return 0;
}