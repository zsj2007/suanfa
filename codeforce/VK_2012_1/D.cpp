#include<bits/stdc++.h>
using namespace std;
#define M 1000005
struct Node{
    int l,r;
    long long sum;
    int flag;
}tree[M*4];
int n,m;
long long num[M];
void build(const int u,int l,int r)
{
    
    if(l==r)
    {
        tree[u].l=tree[u].r=l;
        tree[u].sum=num[l];
        tree[u].flag=1;


        return ;
    }
    else{
        int w=(l+r)/2;//
        build(2*u,l,w);
        build(2*u+1,w+1,r);
      
        tree[u].l=tree[2*u].l;
        tree[u].r=tree[2*u+1].r;
        int tmp=tree[2*u+1].r-tree[2*u].l+1;
        int temp=0;
        while(tmp!=1)
        {
            tmp>>=1;//
            temp++;
        }
        tree[u].flag=temp&1;//
        if(tree[u].flag==1)
        tree[u].sum=tree[2*u].sum|tree[2*u+1].sum;
        else{
            tree[u].sum=tree[2*u].sum^tree[2*u+1].sum;
        }
    }
}
void update(int u,int l,int r,int p,int x)
{
    if(l==r)
    {tree[u].sum=x;
        return;}
    else{
        int mid=(l+r)/2;
        if(mid>=p)
        {
            update(2*u,l,mid,p,x);
        }
        else{
            update(2*u+1,mid+1,r,p,x);

        }
        if(tree[u].flag==1)
        tree[u].sum=tree[2*u].sum|tree[2*u+1].sum;
        else{
            tree[u].sum=tree[2*u].sum^tree[2*u+1].sum;
        }
        

    }

}
int main()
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


}