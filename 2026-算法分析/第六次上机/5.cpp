#include<bits/stdc++.h>
using namespace std;
struct Point{
    double x,y;
    Point operator - (const Point& a)const{
        return {x-a.x,y-a.y};
    }
    Point operator + (const Point& a)const{
        return {x+a.x,y+a.y};
    }
    bool operator <(const Point& a)const{
        return {
            x<a.x||(x==a.x&&y<a.y)
        };
    }

};
typedef Point Vector;
#define M 2005
Point p[M],ch[M];
double Cross(Vector A,Vector B)
{
    return A.x*B.y-B.x*A.y;
}
double Dot(Vector a,Vector b)
{
    return a.x*b.x+a.y*b.y;
}
double length(Vector a)
{
     return sqrt(Dot(a,a));
}
int convexHull(Point* p,int n,Point* ch)
{
    sort(p,p+n);
    int m=0;
    for(int i=0;i<n;++i)
    {
        while(m>1&&Cross(ch[m-1]-ch[m-2],p[i]-ch[m-2])<=0)
        m--;
        ch[m++]=p[i];
    }
    int k=m;
    for(int i=n-2;i>=0;--i)
    {
        while(m>k&&Cross(ch[m-1]-ch[m-2],p[i]-ch[m-2])<=0)
        m--;
        ch[m++]=p[i];
    }
    if(n>1)
    m--;
    return m;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        cin>>p[i].x>>p[i].y;
    }
    int m=convexHull(p,n,ch);
    double ans=0;
    for(int i=0;i<m-1;i++){
        Vector tmp=ch[i+1]-ch[i];
        ans+=length(tmp);

    }
    Vector temp=ch[m-1]-ch[0];
    ans+=length(temp);
    cout<<fixed<<setprecision(2)<<ans<<endl;
    return 0;
    

}
