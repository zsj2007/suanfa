#include<bits/stdc++.h>
using namespace std;
using ll = long long;

struct Point {
    ll x, y;

    Point operator + (const Point& b) const {
        return {x + b.x, y + b.y};
    }

    Point operator - (const Point& b) const {
        return {x - b.x, y - b.y};
    }
};

// 点积
ll dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

// 叉积
ll cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    for(int i=1;i<=n;i++) {
       Point a,b;
        cin>>a.x>>a.y>>b.x>>b.y;
        cout<<cross(a,b)<<endl;}
        return 0;
    }