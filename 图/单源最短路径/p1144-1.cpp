#include<bits/stdc++.h>
using namespace std;

const int N=1000005;
const int M=4000005;
const int MOD=100003;

int n,m;
int h[N],to[M],nxt[M],cnt;
int dis[N],ans[N];

void add(int a,int b)
{
    to[++cnt]=b;
    nxt[cnt]=h[a];
    h[a]=cnt;
}

void bfs()
{//链式前向星存的是同一起点的不同边，直接用他代替BFS的上下左右
    memset(dis,-1,sizeof(dis));

    queue<int> q;

    dis[1]=0;
    ans[1]=1;
    q.push(1);

    while(!q.empty())
    {
        int u=q.front();
        q.pop();

        for(int i=h[u];i;i=nxt[i])
        {
            int v=to[i];

            //第一次到达v
            if(dis[v]==-1)
            {
                dis[v]=dis[u]+1;
                ans[v]=ans[u];
                q.push(v);
            }
            //又找到一条同样长度的最短路
            else if(dis[v]==dis[u]+1)
            {
                ans[v]=(ans[v]+ans[u])%MOD;
            }
        }
    }
}

int main()
{
    scanf("%d%d",&n,&m);

    for(int i=1;i<=m;i++)
    {
        int a,b;
        scanf("%d%d",&a,&b);

        add(a,b);
        add(b,a);
    }

    bfs();

    for(int i=1;i<=n;i++)
        printf("%d\n",ans[i]);

    return 0;
}