#include<bits/stdc++.h>
using namespace std;
using ll = long long;

#define M 100005

struct Point {
    ll x, y;

    Point operator-(const Point& p) const {
        return {x-p.x, y-p.y};
    }
};

ll cross(Point a, Point b) {
    return a.x*b.y-a.y*b.x;
}

int sgn(ll x) {
    return (x>0)-(x<0);
}

struct Line {
    Point a, b;
} line[M];

// 判断两条线段是否严格相交
bool intersect(int i, int j) {
    Point a=line[i].a, b=line[i].b;
    Point c=line[j].a, d=line[j].b;

    ll d1=cross(b-a,c-a);
    ll d2=cross(b-a,d-a);
    ll d3=cross(d-c,a-c);
    ll d4=cross(d-c,b-c);

    return sgn(d1)*sgn(d2)<0
        && sgn(d3)*sgn(d4)<0;
}
    
/*
// 判断点 c 是否在线段 ab 上
bool onSegment(Point a,Point b,Point c)
{
    return cross(b-a,c-a)==0 &&
           min(a.x,b.x)<=c.x &&
           c.x<=max(a.x,b.x) &&
           min(a.y,b.y)<=c.y &&
           c.y<=max(a.y,b.y);
}

// 判断两条线段是否相交，包含端点和共线重叠
bool intersect(int i,int j)
{
    Point a=line[i].a,b=line[i].b;
    Point c=line[j].a,d=line[j].b;

    ll d1=cross(b-a,c-a);
    ll d2=cross(b-a,d-a);
    ll d3=cross(d-c,a-c);
    ll d4=cross(d-c,b-c);

    // 严格相交
    if(sgn(d1)*sgn(d2)<0 &&
       sgn(d3)*sgn(d4)<0)
        return true;

    // 端点接触及共线重叠
    if(d1==0 && onSegment(a,b,c)) return true;
    if(d2==0 && onSegment(a,b,d)) return true;
    if(d3==0 && onSegment(c,d,a)) return true;
    if(d4==0 && onSegment(c,d,b)) return true;

    return false;
}
*/
// 当前扫描线横坐标
ll X;

// 求线段与扫描线交点的纵坐标
long double getY(int i) {
    Point a=line[i].a, b=line[i].b;

    return a.y+(long double)(b.y-a.y)
           *(X-a.x)/(b.x-a.x);
}

// set比较器
struct Cmp {
    bool operator()(int i,int j) const {
        long double y1=getY(i);
        long double y2=getY(j);

        if(y1!=y2) return y1<y2;
        return i<j;
    }
};

// 扫描线事件
struct Event {
    ll x;
    int id;
    int type; // 0进入，1离开

    bool operator<(const Event& e) const {
        if(x!=e.x) return x<e.x;
        return type<e.type;
    }
};

vector<Event> events;
set<int,Cmp> T;

bool solve() {
    sort(events.begin(),events.end());

    for(auto e:events) {
        X=e.x;
        int id=e.id;

        if(e.type==0) {
            // 插入线段
            auto it=T.insert(id).first;//触发set重排

            // 判断上方线段
            auto up=next(it);
            if(up!=T.end() && intersect(id,*up))
                return true;

            // 判断下方线段
            if(it!=T.begin()) {
                auto down=prev(it);
                if(intersect(id,*down))
                    return true;
            }
        }
        else {
            auto it=T.find(id);
            auto up=next(it);

            // 判断删除后新产生的相邻关系
            if(it!=T.begin() && up!=T.end()) {
                auto down=prev(it);

                if(intersect(*down,*up))
                    return true;
            }

            T.erase(it);
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin>>n;

    for(int i=1;i<=n;i++) {
        auto &[a,b]=line[i];
        cin>>a.x>>a.y>>b.x>>b.y;

        // 保证a是左端点，b是右端点
        if(a.x>b.x) swap(a,b);

        events.push_back({a.x,i,0});
        events.push_back({b.x,i,1});
    }

    cout<<(solve()?"YES":"NO")<<endl;
}