#include<bits/stdc++.h>
using namespace std;
#define M 500005
int num[M],tr[M];
int n,m;
int lowbit(int x)
{
    return x&(-x);
}
void add(int pos,int nub)
{
    for(int i=pos;i<=n;i+=lowbit(i))
    {
        tr[i]+=nub;
    }
}
int query1(int pos)
{
    int ans=0;
    for(int i=pos;i>=1;i-=lowbit(i))
    {
        ans+=tr[i];
    }
    return ans;
}
int query2(int be,int en)
{
    return query1(en)-query1(be-1);
}
int main()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
   for(int i=1;i<=n;i++)
{
    tr[i]+=num[i];

    int j=i+lowbit(i);

    if(j<=n)
        tr[j]+=tr[i];
}//O(N)
    for(int j=0;j<m;j++)
    {
        int op,x,y;
        cin>>op;
        if(op==1)
        {
            cin>>x>>y;
            add(x,y);
        }
        if(op==2)
        {
            cin>>x>>y;
            cout<<query2(x,y)<<endl;
        }
    }
    return 0;
}