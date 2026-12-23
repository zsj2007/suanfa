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
    return cross(b - a, c - a) == 0;
}
#define M 100005 
vector<Point> point(M);
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,t;
    cin>>t;
    while (t>0)
    {
        t--;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            cin>>point[i].x>>point[i].y;
        }
        for(int i=3;i<=n;i++)
        {
            if(!onSegment(point[1],point[2],point[i]))
            {
                cout<<'h'<<'o'<<'w'<<'?'<<endl;
                break;
            }
            if(i==n)
            {
                cout<<'b'<<'o'<<'o'<<' '<<'h'<<'o'<<'w'<<'!'<<' '<<'b'<<'o'<<'o'<<' '<<'h'<<'o'<<'w'<<'!'<<endl;
            }
        }
    }
    return 0;

    
}