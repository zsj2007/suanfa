#include<bits/stdc++.h>
using namespace std;

using ll = long long;

struct Point
{
    ll x, y;

    // 先按照 x 排序，再按照 y 排序
    bool operator<(const Point& b) const
    {
        if(x != b.x)
            return x < b.x;
        return y < b.y;
    }

    bool operator==(const Point& b) const
    {
        return x == b.x && y == b.y;
    }
};

// ==================== 基础运算 ====================

// 向量 AB × AC
// > 0：左转
// < 0：右转
// = 0：共线
ll cross(Point a, Point b, Point c)
{
    return (b.x-a.x)*(c.y-a.y)
         - (b.y-a.y)*(c.x-a.x);
}

// 两点距离的平方
ll dis2(Point a, Point b)
{
    ll dx = a.x-b.x;
    ll dy = a.y-b.y;

    return dx*dx + dy*dy;
}

// 两点距离
long double dis(Point a, Point b)
{
    return sqrtl((long double)dis2(a,b));
}

// 判断点 C 是否在线段 AB 上
// 包含端点
bool onSegment(Point a, Point b, Point c)
{
    return cross(a,b,c)==0 &&
           min(a.x,b.x)<=c.x &&
           c.x<=max(a.x,b.x) &&
           min(a.y,b.y)<=c.y &&
           c.y<=max(a.y,b.y);
}

// ==================== Andrew 凸包 ====================

// p：原始点集
// keep_all = false：只保留凸包角点
// keep_all = true ：保留所有凸包边界点
//
// 返回逆时针排列的凸包
// 不重复存储起点
// 时间复杂度 O(n log n)
//Andrew 算法和 Graham 一样，输出的凸包顶点都是逆时针排列的
vector<Point> andrew(vector<Point> p,
                     bool keep_all = false)
{
    sort(p.begin(),p.end());

    // 删除重复点
    p.erase(unique(p.begin(),p.end()),p.end());

    int n = p.size();

    if(n<=2)
        return p;

    // 特判所有点共线
    bool collinear = true;

    for(int i=2;i<n;i++)
    {
        if(cross(p[0],p[1],p[i])!=0)
        {
            collinear = false;
            break;
        }
    }

    if(collinear)
    {
        if(keep_all)
            return p;

        return {p.front(),p.back()};
    }

    // 判断是否弹出栈顶
    auto bad = [&](Point a, Point b, Point c)
    {
        if(keep_all)
            return cross(a,b,c)<0;

        return cross(a,b,c)<=0;
    };

    vector<Point> lower,upper;

    // 构建下凸壳：从左向右
    for(int i=0;i<n;i++)
    {
        while(lower.size()>=2 &&
              bad(lower[lower.size()-2],
                  lower.back(),p[i]))
        {
            lower.pop_back();
        }

        lower.push_back(p[i]);
    }

    // 构建上凸壳：从右向左
    for(int i=n-1;i>=0;i--)
    {
        while(upper.size()>=2 &&
              bad(upper[upper.size()-2],
                  upper.back(),p[i]))
        {
            upper.pop_back();
        }

        upper.push_back(p[i]);
    }

    // 删除上下凸壳重复的端点
    lower.pop_back();
    upper.pop_back();

    // 合并上下凸壳
    lower.insert(lower.end(),
                 upper.begin(),upper.end());

    return lower;
}

// ==================== 凸包面积 ====================

// 使用三角形剖分
// 返回面积的两倍，避免浮点误差
// 输入：逆时针排列的凸包
// 时间复杂度 O(h)

ll area2(const vector<Point>& hull)
{
    ll ans = 0;

    int n = hull.size();

    for(int i=1;i+1<n;i++)
    {
        ans += cross(hull[0],hull[i],hull[i+1]);
    }

    return ans;
}

// 返回实际面积
long double area(const vector<Point>& hull)
{
    return (long double)area2(hull)/2;
}

// ==================== 凸包周长 ====================

// 输入：按顺序排列的凸包
// 时间复杂度 O(h)

long double perimeter(const vector<Point>& hull)
{
    long double ans = 0;

    int n = hull.size();

    for(int i=0;i<n;i++)
    {
        int j = (i+1)%n;

        ans += dis(hull[i],hull[j]);
    }

    return ans;
}

// ==================== 最近点对 ====================

struct PairAns
{
    Point a,b; // 最近的两个点
    ll d2;     // 最近距离的平方
};

// 输入：原始点集，至少有两个点
// 注意：不能提前去重，也不能先求凸包
// 时间复杂度 O(n log n)
// 空间复杂度 O(n)

PairAns closestPair(vector<Point> p)
{
    int n = p.size();

    // 首先按照 x 坐标排序
    sort(p.begin(),p.end());

    vector<Point> tmp(n);

    PairAns ans = {p[0],p[1],dis2(p[0],p[1])};

    // 更新最近点对
    auto update = [&](Point a, Point b)
    {
        ll d = dis2(a,b);

        if(d<ans.d2)
            ans = {a,b,d};
    };

    // 按照 y 坐标排序
    auto cmpY = [](Point a, Point b)
    {
        if(a.y!=b.y)
            return a.y<b.y;

        return a.x<b.x;
    };

    // 分治处理区间 [l,r)
    // 递归结束后，该区间按照 y 坐标有序
    function<void(int,int)> solve =
        [&](int l,int r)
    {
        // 点数较少时暴力求解
        if(r-l<=3)
        {
            for(int i=l;i<r;i++)
            {
                for(int j=i+1;j<r;j++)
                {
                    update(p[i],p[j]);
                }
            }

            sort(p.begin()+l,p.begin()+r,cmpY);

            return;
        }

        int mid = l+(r-l)/2;

        // 必须在递归前保存分割线
        ll midx = p[mid].x;

        // 分治求解左右两部分
        solve(l,mid);
        solve(mid,r);

        // 归并：让整个区间按照 y 有序
        merge(p.begin()+l,p.begin()+mid,
              p.begin()+mid,p.begin()+r,
              tmp.begin()+l,cmpY);

        copy(tmp.begin()+l,tmp.begin()+r,
             p.begin()+l);

        // 筛选分割线附近的点
        vector<Point> strip;

        for(int i=l;i<r;i++)
        {
            ll dx = p[i].x-midx;

            // 横坐标差已经过大
            if(dx*dx>=ans.d2)
                continue;

            // strip 中的点按照 y 有序
            for(int j=(int)strip.size()-1;j>=0;j--)
            {
                ll dy = p[i].y-strip[j].y;

                // 纵坐标差已经过大
                if(dy*dy>=ans.d2)
                    break;

                update(p[i],strip[j]);
            }

            strip.push_back(p[i]);
        }
    };

    solve(0,n);

    return ans;
}

// 判断点 p 与凸包的位置关系
// hull：Andrew 返回的逆时针凸包
// 可以包含边上的中间共线点
//
// 返回  1：严格内部
// 返回  0：凸包边界
// 返回 -1：凸包外部
//
// 时间复杂度 O(h)

int inConvex(const vector<Point>& hull, Point p)
{
    int n = hull.size();

    // 特判退化凸包
    if(n==0)
        return -1;

    if(n==1)
        return p==hull[0] ? 0 : -1;

    if(n==2)
        return onSegment(hull[0],hull[1],p) ? 0 : -1;

    // 所有点共线
    if(area2(hull)==0)
        return onSegment(hull.front(),hull.back(),p)
               ? 0 : -1;

    bool boundary = false;

    for(int i=0;i<n;i++)
    {
        int j = (i+1)%n;

        ll c = cross(hull[i],hull[j],p);

        // 位于任意一条边的右侧
        if(c<0)
            return -1;

        if(c==0)
            boundary = true;
    }

    return boundary ? 0 : 1;
}
// 二分判断点是否在凸包内部
//
// 必须输入严格凸包：andrew(p,false)
// 必须逆时针排列
//
// 返回  1：严格内部
// 返回  0：凸包边界
// 返回 -1：凸包外部
//
// 时间复杂度 O(log h)

int inConvexFast(const vector<Point>& hull, Point p)
{
    int n = hull.size();

    if(n==0)
        return -1;

    if(n==1)
        return p==hull[0] ? 0 : -1;

    if(n==2)
        return onSegment(hull[0],hull[1],p) ? 0 : -1;

    Point o = hull[0];

    ll c1 = cross(o,hull[1],p);
    ll c2 = cross(o,hull[n-1],p);

    // 不在整个凸包的扇形角度范围内
    if(c1<0 || c2>0)
        return -1;

    // 判断是否在第一条边上
    if(c1==0)
        return onSegment(o,hull[1],p) ? 0 : -1;

    // 判断是否在最后一条边上
    if(c2==0)
        return onSegment(o,hull[n-1],p) ? 0 : -1;

    // 二分寻找 p 所在的扇形区域
    int l=1,r=n-1;

    while(r-l>1)
    {
        int mid=(l+r)/2;

        if(cross(o,hull[mid],p)>=0)
            l=mid;
        else
            r=mid;
    }

    // 此时 p 位于 OP[l] 与 OP[r] 之间
    // 只需要判断最后一条边
    ll c = cross(hull[l],hull[r],p);

    if(c<0)
        return -1;

    if(c==0)
        return 0;

    return 1;
}
// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    vector<Point> p(n);

    for(int i=0;i<n;i++)
        cin>>p[i].x>>p[i].y;

    // 1. 仅包含凸包角点
    vector<Point> hull = andrew(p,false);

    cout<<"Hull vertices: "<<hull.size()<<'\n';

    for(Point a:hull)
        cout<<a.x<<' '<<a.y<<'\n';

    // 2. 包含全部凸包边界点
    vector<Point> boundary = andrew(p,true);

    cout<<"Boundary points: "<<boundary.size()<<'\n';

    for(Point a:boundary)
        cout<<a.x<<' '<<a.y<<'\n';

    cout<<fixed<<setprecision(10);

    // 3. 凸包面积
    cout<<"Area: "<<area(hull)<<'\n';

    // 4. 凸包周长
    cout<<"Perimeter: "<<perimeter(hull)<<'\n';

    // 5. 最近点对
    if(n>=2)
    {
        PairAns ans = closestPair(p);

        cout<<"Closest pair:\n";

        cout<<ans.a.x<<' '<<ans.a.y<<'\n';
        cout<<ans.b.x<<' '<<ans.b.y<<'\n';

        cout<<"Distance squared: "<<ans.d2<<'\n';

        cout<<"Distance: "
            <<sqrtl((long double)ans.d2)<<'\n';
    }
    //6.点在凸包内
    vector<Point> hull = andrew(p,false);

Point q;
cin>>q.x>>q.y;

int ans = inConvex(hull,q);

if(ans==1)
    cout<<"Inside\n";
else if(ans==0)
    cout<<"Boundary\n";
else
    cout<<"Outside\n";

    return 0;
}