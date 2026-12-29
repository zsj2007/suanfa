#include<bits/stdc++.h>
using namespace std;

#define M 200005

struct Edge
{
    int to;
    int nxt;
};

Edge edge[2*M];
int h[M],cnt;
int n,m;
int dis[M];

void add(int u,int v)
{
    edge[++cnt].to=v;
    edge[cnt].nxt=h[u];
    h[u]=cnt;
}

void bfs(int s)
{
    memset(dis,-1,sizeof(dis));

    queue<int> qu;

    qu.push(s);
    dis[s]=0;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            if(dis[v]!=-1)
                continue;

            dis[v]=dis[u]+1;
            qu.push(v);
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;
    

    for(int i=0;i<m;i++)
    {
        int u,v;
        cin>>u>>v;

        add(u,v);
        add(v,u);
    }

    bfs(1);

    for(int i=1;i<=n;i++)
        cout<<dis[i]<<" ";

    return 0;
}