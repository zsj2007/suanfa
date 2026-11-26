#include <bits/stdc++.h>
#define M 500005
using namespace std;

const long long INF = LLONG_MAX;
int n, m, s, cnt;
int to[M], val[M], nxt[M], h[M];
int vis[M], idx[M], id[M], in[M];
long long dis[M];
queue<int> qu;

void add(int a, int b, int c)
{
    to[++cnt] = b;
    val[cnt] = c;
    nxt[cnt] = h[a];
    h[a] = cnt;
    ++in[b];
}

void toposort()
{
    queue<int> q;
    for (int a = 1; a <= n; ++a)
    {
        if (in[a] == 0)
            q.push(a);
    }

    int pos = 0;
    while (!q.empty())
    {
        int a = q.front();
        q.pop();

        idx[++pos] = a;
        id[a] = pos;

        for (int i = h[a]; i; i = nxt[i])
        {
            if (--in[to[i]] == 0)
                q.push(to[i]);
        }
    }
}

void spfa()
{
    dis[s] = 0;
    vis[s] = 1;
    qu.push(s);

    while (!qu.empty())
    {
        int a=qu.front();
        qu.pop();
        vis[a]=0;

        for (int i=h[a];i;i=nxt[i])
    {
            if (dis[to[i]]>dis[a]+val[i])
            {
                dis[to[i]]=dis[a]+val[i];
                if (!vis[to[i]])
                {
                    qu.push(to[i]);
                    vis[to[i]] = 1;
                }
            }
        }}
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i)
    {
        int a, b, c;
        scanf("%d%d%d",&a,&b,&c);
        add(a,b,c);
    }

    for (int i =1; i<=n;++i)
        dis[i] =INF;

    toposort();
    s = 1;
    spfa();
    for(int i=1;i<=n;i++)
    {
        printf("%d ",idx[i]);
    }
    cout<<endl;
    for (int i = 1; i <= n; ++i)
    {
        if(dis[i]==INF)
        {
            printf("-1 ");
        }
        else
        printf("%lld ", dis[i]);
    }

    return 0;
}