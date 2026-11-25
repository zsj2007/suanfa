#include<bits/stdc++.h>
using namespace std;

#define M 10005
#define inf 1000000000

int to[M],nxt[M],h[M],cnt,val[M];
int n,m;

void add(int a,int b,int w)
{
    to[++cnt]=b;
    val[cnt]=w;
    nxt[cnt]=h[a];
    h[a]=cnt;
}

int dis[M];
bool vis[M];

struct node
{
    int v,w;

    friend bool operator<(node a,node b)
    {
        return a.w>b.w;
    }
}tmp;

priority_queue<node> q;

void dijkstra(int s)
{
    for(int i=1;i<=n;i++)
        dis[i]=inf;

    dis[s]=0;

    tmp.v=s;
    tmp.w=0;
    q.push(tmp);

    while(!q.empty())
    {
        int u=q.top().v;
        q.pop();

        if(vis[u])
            continue;

        vis[u]=1;

        for(int i=h[u];i;i=nxt[i])
        {
            if(dis[to[i]]>dis[u]+val[i])
            {
                dis[to[i]]=dis[u]+val[i];

                tmp.v=to[i];
                tmp.w=dis[to[i]];
                q.push(tmp);
            }//链式前向星不用遍历所有其他点了，沿着h[i]的cnt序向下遍历就行把u能到达的位置更新就行
        }
    }
}

int main()
{
    scanf("%d%d",&n,&m);

    for(int i=0;i<m;i++)
    {
        int a,b;
        scanf("%d%d",&a,&b);

        add(a,b,1);
        add(b,a,1);
    }

    dijkstra(1);

    for(int i=1;i<=n;i++)
        printf("%d ",dis[i]);

    return 0;
}