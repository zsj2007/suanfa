//一个无向图是树——边数=点数-1且全联通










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
    fill(dis+1,dis+n+1,-1);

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

void solve()
{
    cin>>n>>m;

    cnt=0;
    fill(h+1,h+n+1,0);

    for(int i=0;i<m;i++)
    {
        int u,v;
        cin>>u>>v;

        add(u,v);
        add(v,u);
    }

    if(m!=n-1)
    {
        cout<<"No\n";
        return;
    }

    bfs(1);

    for(int i=1;i<=n;i++)
    {
        if(dis[i]==-1)
        {
            cout<<"No\n";
            return;
        }
    }

    cout<<"Yes\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;

    while(T--)
        solve();

    return 0;
}