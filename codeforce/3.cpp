#include<bits/stdc++.h>
using namespace std;
#define M 1000006
int n;
int num[M],r[M],l[M];
int tr[M];
long long ans;
unordered_map<int,int> cnt;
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
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    /*l[1]=1;
    r[n]=1;
    for(int i=2;i<n;i++)
    {
        int tmp=i-1;
        while(tmp>=0&&num[tmp]!=num[i])
        {
            tmp--;
        }
        if(tmp==0)
        {
            l[i]=1;
        }
        else
        {
            l[i]=l[tmp]+1;
        }
    }
     for(int i=n-1;i>=1;i--)
    {
        int tmp=i+1;
        while(tmp<=n+1&&num[tmp]!=num[i])
        {
            tmp++;
        }
        if(tmp==n+1)
        {
            r[i]=1;
        }
        else{
            r[i]=r[tmp]+1;
        }
    }*/


for(int i=1;i<=n;i++)
{
    l[i]=++cnt[num[i]];
}

cnt.clear();

for(int i=n;i>=1;i--)
{
    r[i]=++cnt[num[i]];
}
    for(int i=2;i<=n;i++)
    {
        add(l[i-1],1);
        ans+=1LL*query2(r[i]+1,n);

    }
    cout<<ans<<endl;
    return 0;

}