#include<bits/stdc++.h>
using namespace std;
using ll = long long;

struct Point {
    ll x, y;

    Point operator-(const Point& b) const {
        return {x-b.x, y-b.y};
    }

    bool operator<(const Point& b) const {
        if(y != b.y) return y < b.y;
        return x < b.x;
    }

    bool operator==(const Point& b) const {
        return x == b.x && y == b.y;
    }
};

// 叉乘
ll cross(Point a, Point b) {
    return a.x*b.y - a.y*b.x;
}

// 模长平方
ll len2(Point a) {
    return a.x*a.x + a.y*a.y;
}

// Graham扫描法
vector<Point> convexHull(vector<Point> p) {
    // 1. 排序、去重
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());

    if(p.size() <= 2) return p;

    // 2. 选取基准点
    Point p0 = p[0];

    // 3. 极角排序
    sort(p.begin()+1, p.end(), [&](const Point& a, const Point& b) {
        ll c = cross(a-p0, b-p0);

        if(c != 0) return c > 0;

        return len2(a-p0) < len2(b-p0);
    });

    // 4. 单调栈维护凸包
    vector<Point> st;

    for(auto c : p) {
        while(st.size() >= 2 &&
              cross(st.back()-st[st.size()-2],
                    c-st.back()) <= 0) {
            st.pop_back();
        }

        st.push_back(c);
    }

    return st;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Point> p(n);

    for(auto& a : p)
        cin >> a.x >> a.y;

    vector<Point> hull = convexHull(p);

    cout << hull.size() << '\n';

    for(auto a : hull)
        cout << a.x << ' ' << a.y << '\n';

    return 0;
}
/*

复杂度
- 排序：\(O(n\log n)\)
- 扫描：\(O(n)\)
- 总时间复杂度：\(O(n\log n)\)
- 空间复杂度：\(O(n)\)
不保留凸包边上的非极端共线点，输出逆时针排列的凸包顶点，支持重复点和全体共线的情况。使用 long long 计算叉乘和距离平方，需要保证不溢出。
*/