#include<bits/stdc++.h>
#define M 500005
using namespace std;
const int INF=2147483647;
int n,m,s,cnt;
int dis[M],to[M],val[M],nxt[M],h[M];
int vis[M];
void add(int a,int b,int c)
{
to[++cnt]=b;
val[cnt]=c;
nxt[cnt]=h[a];
h[a]=cnt;
}
queue<int>qu;
void spfa()
{
dis[s]=0;
vis[s]=1;
qu.push(s);


while(!qu.empty())
{
    int a=qu.front();
    qu.pop();
    vis[a]=0;
    for(int i=h[a];i;i=nxt[i])
{
    if(dis[to[i]]>dis[a]+val[i])
    {dis[to[i]]=dis[a]+val[i];
        qu.push(to[i]);
}//chong fu

}


}}
int main()
{
    scanf("%d%d%d",&n,&m,&s);
    for(int i=1;i<=m;i++)
    {
        int a,b,c;
        scanf("%d%d%d",&a,&b,&c);
        add(a,b,c);
    }
    for(int i=1;i<=n;i++)
    {
        dis[i]=INF;
    }
    spfa();

    for(int i=1;i<=n;i++)
    {
        printf("%d ",dis[i]);
    }
    return 0;
}