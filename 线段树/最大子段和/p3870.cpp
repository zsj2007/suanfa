#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 100005;

int a[N];

struct Node
{
    int l, r;

    int sum;
    int lazy;
};

Node tree[N * 4];
bool inrange(int l,int r,int u)
{
    return (l<=tree[u].l&&r>=tree[u].r);

}
bool outrange(int l,int r,int u)
{
    return (l>tree[u].r||r<tree[u].l);

}//o(logn)
void maketag(int lazy,int u)
{
    if(lazy!=0)
{
    tree[u].sum =(tree[u].r-tree[u].l+1)-tree[u].sum;
    tree[u].lazy ^=1;//lazy=(lazy+1)%2
}
}
void pushup(int u)
{
    tree[u].sum=tree[2*u].sum+tree[2*u+1].sum;

}
void pushdown(int l,int r,int u)
{

    maketag(tree[u].lazy,2*u);
    maketag(tree[u].lazy,2*u+1);
    tree[u].lazy=0;

}
void build(int l,int r,int m)
{
    if(l==r)
    {
        tree[m].l=tree[m].r=l;
        tree[m].sum=a[l];
        return;
    }
    int mid=(l+r)>>1;
    build(l,mid,2*m);
    build(mid+1,r,2*m+1);
    pushup(m); //o(2n-1)
    tree[m].l=tree[2*m].l;
    tree[m].r=tree[2*m+1].r;
}


void update(int u,int l,int r)
{
    if(inrange(l,r,u))
    maketag(1,u);
    else if(!outrange(l,r,u))
    {
        
        pushdown(l,r,u);
        update(2*u,l,r);
        update(2*u+1,l,r);
        pushup(u);
        
    }

}
int  query1(int l,int r,int u)
{
    if(inrange( l, r, u))
    return tree[u].sum;
    else if(!outrange( l, r, u))
    {
        
        pushdown(l,r,u);
        return query1(l,r,2*u)+query1(l,r,2*u+1);
    }
    else
    return 0;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        a[i]=0;
    }
    build(1, n, 1);
    while (m--)
    {
        int op;
        cin >> op;

        if (op == 0)
        {
            int L, R;
            

            cin >> L >> R ;

            // 区间 [L,R] 每个数都 +x
            update(1, L, R);
        }
        else if (op == 1)
        {
            int L, R;
            cin >> L >> R;

            // 查询区间 [L,R] 的和
            cout<< query1(L,R,1)<<endl;;
        }
    }

    return 0;
}