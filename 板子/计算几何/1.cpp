#include<bits/stdc++.h>
using namespace std;

const double EPS = 1e-8;
const double PI = acos(-1.0);

// 浮点数符号判断
int sgn(double x) {
    if(x > EPS) return 1;
    if(x < -EPS) return -1;
    return 0;
}

struct Point {
    double x, y;

    Point operator+(const Point& b) const {
        return {x+b.x, y+b.y};
    }

    Point operator-(const Point& b) const {
        return {x-b.x, y-b.y};
    }

    Point operator*(double k) const {
        return {x*k, y*k};
    }

    Point operator/(double k) const {
        return {x/k, y/k};
    }

    // 精确字典序，用于 sort、set、max、min
    bool operator<(const Point& b) const {
        if(x != b.x) return x < b.x;
        return y < b.y;
    }

    // 几何意义下的近似相等
    bool operator==(const Point& b) const {
        return sgn(x-b.x)==0 && sgn(y-b.y)==0;
    }
};

using Vector = Point;

// 点积
double dot(Vector a, Vector b) {
    return a.x*b.x + a.y*b.y;
}

// 叉积
double cross(Vector a, Vector b) {
    return a.x*b.y - a.y*b.x;
}

// 模长平方
double len2(Vector a) {
    return dot(a,a);
}

// 模长
double length(Vector a) {
    return hypot(a.x,a.y);
}

// 两点间距离
double distance(Point a, Point b) {
    return length(b-a);
}

// 三角形 ABC 有向面积的两倍
double area2(Point a, Point b, Point c) {
    return cross(b-a,c-a);
}





//线
struct Line {
    Point a,b;

    // 获取方向向量
    Vector direction() const {
        return b-a;
    }

    // 参数方程
    Point getPoint(double t) const {
        return a+(b-a)*t;
    }
};

//点与线
// 判断 C 在有向直线 AB 的哪一侧
//  1：左侧
//  0：共线
// -1：右侧
int relation(Point a, Point b, Point c) {
    return sgn(cross(b-a,c-a));
}

// 判断两个非零向量是否平行
bool parallel(Vector a, Vector b) {
    return sgn(cross(a,b))==0;
}

// 判断 C 是否在线段 AB 上（包含端点）
bool onSegment(Point a, Point b, Point c) {
    if(a == b) return a == c;

    return sgn(cross(b-a,c-a))==0
        && sgn(dot(a-c,b-c))<=0;
}

// 判断两线段严格相交
// 不包含端点接触和共线重合
bool intersectProper(Point a, Point b,
                     Point c, Point d) {
    int d1 = relation(a,b,c);
    int d2 = relation(a,b,d);
    int d3 = relation(c,d,a);
    int d4 = relation(c,d,b);

    return d1*d2<0 && d3*d4<0;
}

// 判断两线段是否相交
// 包含端点接触、共线重合
bool intersect(Point a, Point b,
               Point c, Point d) {
    if(intersectProper(a,b,c,d)) return true;

    if(onSegment(a,b,c)) return true;
    if(onSegment(a,b,d)) return true;
    if(onSegment(c,d,a)) return true;
    if(onSegment(c,d,b)) return true;

    return false;
}


const int INF = 0x3f3f3f3f;

// -1 ：不相交
//  1 ：唯一交点，坐标存入 ans
// INF：无穷多个交点

int segmentIntersection(Point a, Point b,
                        Point c, Point d,
                        Point &ans) {
    // 不相交
    if(!intersect(a,b,c,d))
        return -1;

    // 处理退化为单点的线段
    if(a == b) {
        ans = a;
        return 1;
    }

    if(c == d) {
        ans = c;
        return 1;
    }

    // 不平行，直接求交点
    if(lineIntersection(a,b,c,d,ans))
        return 1;

    // 平行且相交，处理共线情况
    Point L,R;
    overlap(a,b,c,d,L,R);

    // 仅端点接触
    if(L == R) {
        ans = L;
        return 1;
    }

    // 存在重合线段
    return INF;
}