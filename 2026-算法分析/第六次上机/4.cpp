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

// 判断符号
int sgn(ll x) {
    return (x > 0) - (x < 0);
}

// 判断 C 是否在线段 AB 上（包含端点）
bool onSegment(Point a, Point b, Point c) {
    return cross(b - a, c - a) == 0
        && dot(a - c, b - c) <= 0;
}

// 判断线段 AB 和 CD 是否相交（包含端点、重合）
bool intersect(Point a, Point b, Point c, Point d) {
    ll d1 = cross(b - a, c - a);
    ll d2 = cross(b - a, d - a);
    ll d3 = cross(d - c, a - c);
    ll d4 = cross(d - c, b - c);

    // 相互跨立
    if(sgn(d1) * sgn(d2) < 0 &&
       sgn(d3) * sgn(d4) < 0)
        return true;

    // 边界情况
    if(onSegment(a, b, c)) return true;
    if(onSegment(a, b, d)) return true;
    if(onSegment(c, d, a)) return true;
    if(onSegment(c, d, b)) return true;

    return false;
}
struct Line {
    Point a, b;

    Point getPoint(double t) {
        return a + (b - a) * t;
    }
};
int gongxian(Point a, Point b, Point c, Point d){
    if(fabs((a.y-b.y)*(c.x-d.x)-(c.y-d.y)*(a.x-b.x))<=1e-6)
    {
        int cnt=0;
        if(onSegment(a, b, c)) cnt++;
        if(onSegment(a, b, d)) cnt++;
        if(cnt==0)
        return 1//分离
        else if(cnt==1)
        return 2//部分重合
        else if(cnt==2)
        return 3//完全重合

    }
    else
    return 0//平行不重合 
}
bool intersect(Point a, Point b, Point c, Point d) {
    ll d1 = cross(b - a, c - a);
    ll d2 = cross(b - a, d - a);
    ll d3 = cross(d - c, a - c);
    ll d4 = cross(d - c, b - c);
