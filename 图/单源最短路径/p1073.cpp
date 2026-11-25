#include<bits/stdc++.h>
using namespace std;
#define M 1000005
int to[M],h[M],nxt[M],cnt,num[M];
int to1[M],h1[M],nxt1[M],cnt1;
int anss=-1000000;
int vis[M],vis1[M];
void add(int in,int out,int val)
{
    if(val==1)
    {
        to[++cnt]=out;
        nxt[cnt]=h[in];
        h[in]=cnt;
        to1[++cnt1]=in;
        nxt1[cnt1]=h1[out];
        h1[out]=cnt1;
    }
    else if(val==2)
    { 
        to[++cnt]=out;
        nxt[cnt]=h[in];
        h[in]=cnt;
        to1[++cnt1]=in;
        nxt1[cnt1]=h1[out];
        h1[out]=cnt1;
        to[++cnt]=in;
        nxt[cnt]=h[out];
        h[out]=cnt;
        to1[++cnt1]=out;
        nxt1[cnt1]=h1[in];
        h1[in]=cnt1;

    }
}
struct node{
    int min1;
    int max1;
    int ans;
};
node dp[M];

/*int my_min(int pos)
{
    int m_min=num[pos];
    for(int i=h[pos];i;i=nxt[i])
    {
        m_min=min(m_min,num[to1[i]]);
    }
    return m_min;
}
int my_max(int pos)
{
    int m_max=num[pos];
    for(int i=h[pos];i;i=nxt[i])
    {
        m_max=max(m_max,num[to[i]]);
    }
    return m_max;
}*/
void my_max(int pos)
{
    for(int i=h1[pos];i;i=nxt1[i])
    {
        if(to1[i]==pos)
        continue;
        else
        {

        
        dp[to1[i]].max1=max(num[to1[i]],dp[pos].max1);
        my_max(to1[i]);}
    }
}
void my_min(int pos)
{
    for(int i=h[pos];i;i=nxt[i])
    {
        if(to[i]==pos)
        continue;
        else
        {
            
        dp[to[i]].min1=min(num[to[i]],dp[pos].min1);
        my_min(to[i]);}
    }
}
int main()
{
    int n,m;
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++)
    {
        scanf("%d",&num[i]);
    }
    for(int i=0;i<m;i++)
    {
        int a,b,op;
        scanf("%d%d%d",&a,&b,&op);
        add(a,b,op);

    }
    dp[1].max1=num[1];
    dp[1].min1=num[1];
    dp[n].max1=num[n];
    dp[n].min1=num[n];
    my_max(n);
    my_min(1);
     for(int i=1;i<=n;i++)
    {
        
        dp[i].ans=dp[i].max1-dp[i].min1;
        anss=max(anss,dp[i].ans);
    }
    if(anss<=0)
    printf("0");
    else
    printf("%d",anss);
    return 0;

}//vis没有处理干净