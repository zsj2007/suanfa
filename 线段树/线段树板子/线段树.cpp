#include<bits/stdc++.h>
using namespace std;
#define M 1000005
struct Node{
    int l,r;
    long long sum;
    int tag;
   
}tree[M*4];//建树需要的节点大约是实际点数的4倍
int n,m;
long long num[M];
void build(const int u,int l,int r)
{
    
    if(l==r)
    {
        tree[u].l=tree[u].r=l;
        tree[u].sum=num[l];
        


        return ;
    }
    else{
        int w=(l+r)/2;
        build(2*u,l,w);
        build(2*u+1,w+1,r);
      
        tree[u].l=tree[2*u].l;
        tree[u].r=tree[2*u+1].r;
        /*
        用2*u和2*u+1回溯更新tree[u]
        */
    }
}
void update_dian(int u,int l,int r,int p,int x)
{
    if(l==r)
    {tree[u].sum=x;//需要修改的标志是u，而不是l或r
    return;
    }
    else{
        int mid=(l+r)/2;
        if(mid>=p)
        {
            update_dian(2*u,l,mid,p,x);
        }
        else{
            update_dian(2*u+1,mid+1,r,p,x);

        }
        /*
        用2*u和2*u+1回溯更新tree[u]
        单点修改也需要递归，递归找到修改单点之后哪些部分需要被更新
        还有你不知道num[p]到底对应哪个u
        */
        
        

    }

}
int query_dian(int u,int l,int r,int p)
{
    if(l==r)
    {
        return tree[u].sum;
    }
    else{
        int mid=(l+r)/2;
        if(mid>=p)
        {
            query_dian(2*u,l,mid,p);
        }
        else
        {
            query_dian(2*u+1,mid+1,r,p);
        }
    }
}

bool Inrange(int u,int l,int r)
{
    if(tree[u].l>=l&&tree[u].r<=r)
    {
        return true;
    }
    else{
        return false;
    }
}
bool Outrange(int u,int l,int r)
{
    if(tree.[u].r<l||tree[u].l>r)
    {
        return true;
    }
    else{
        return false;
    }
}
void make_tag(int u,int x)
{
    tree[u].tag+=x;
    tree[u].sum+=x*(tree[u].r-tree[u].l+1);
}
void pushdown(int u)
{
    
    make_tag(2*u,tree[u].tag);
    make_tag(2*u+1,tree[u].tag);
    tree[u].tag=0;
}
void update_qujian(int u,int l,int r,int x)
{
    if(Inrange(u,l,r))
    {
        make_tag(u,x);
    }
    else if(!Outrange(u,l,r))
    {
        int mid=(l+r)/2;
        pushdown(u);//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        update_qujian(2*u,l,r,x);
        update_qujian(2*u+1,l,r,x);
        /*
        用2*u和2*u+1回溯更新tree[u]
        */

    }
}
int query_qujian(int u,int l,int r)
{
    if(Inrange(u,l,r))
    {
        return tree[u].sum;

    }
    else if((!Outrange(u,l,r)))
    {
        pushdown(u);//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
        return query_qujian(2*u,l,r)+query_qujian(2*u+1,l,r);
    }
    else{
        return 0;
    }
}
/*int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=1;i<=1<<n;i++)
    {
        cin>>num[i];
    }
    build(1,1,1<<n);
    
    while(m>0)
    {
        m--;
        int a,b;
        cin>>a>>b;
        update(1,1,1<<n,a,b);
    cout<<tree[1].sum<<endl;}
    return 0;


}*/