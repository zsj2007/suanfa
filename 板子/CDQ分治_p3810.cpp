#include<bits/stdc++.h>
using namespace std;

#define M 200005

int n,k,m;
int tr[M],ans[M];

struct Node
{
    int a,b,c;
    int cnt,res;
}p[M];

// 初始排序：a、b、c 字典序
bool cmp(const Node& x,const Node& y)
{
    if(x.a!=y.a) return x.a<y.a;
    if(x.b!=y.b) return x.b<y.b;
    return x.c<y.c;
}

int lowbit(int x)
{
    return x&(-x);
}

void add(int pos,int v)
{
    for(int i=pos;i<=k;i+=lowbit(i))
        tr[i]+=v;
}

int query(int pos)
{
    int sum=0;
    for(int i=pos;i>0;i-=lowbit(i))
        sum+=tr[i];

    return sum;
}

void CDQ(int l,int r)
{
    if(l==r) return;

    int mid=(l+r)/2;

    CDQ(l,mid);
    CDQ(mid+1,r);

    int i=l;

    // 计算贡献
    for(int j=mid+1;j<=r;j++)
    {
        while(i<=mid && p[i].b<=p[j].b)
        {
            add(p[i].c,p[i].cnt);
            i++;
        }

        p[j].res+=query(p[j].c);
    }

    // 撤销修改
    for(int j=l;j<i;j++)
        add(p[j].c,-p[j].cnt);

    // 归并排序
    inplace_merge(p+l,p+mid+1,p+r+1,
        [](const Node& x,const Node& y){
            return x.b<y.b;
        });
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k;

    for(int i=1;i<=n;i++)
    {
        cin>>p[i].a>>p[i].b>>p[i].c;
        p[i].cnt=1;
    }

    sort(p+1,p+n+1,cmp);

    // 合并完全相同的点
    for(int i=1;i<=n;i++)
    {
        if(m>0 && p[m].a==p[i].a
               && p[m].b==p[i].b
               && p[m].c==p[i].c)
            p[m].cnt++;
        else
            p[++m]=p[i];
    }

    CDQ(1,m);

    for(int i=1;i<=m;i++)
        ans[p[i].res+p[i].cnt-1]+=p[i].cnt;

    for(int i=0;i<n;i++)
        cout<<ans[i]<<'\n';

    return 0;
}