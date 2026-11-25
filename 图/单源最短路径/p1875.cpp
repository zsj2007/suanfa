/*依赖关系可能成环；
花费非负；
我们想不断确定“当前最小花费状态”；
已经确定的最小状态之后不会再被更差的组合推翻。*/
//Dijkstra 不一定非得长成传统的“点沿边走过去”，它本质上是在按最优值从小到大确定状态

#include<bits/stdc++.h>
using namespace std;

#define N 1005

int n;
int cost[N];
long long ans[N];
bool vis[N];

struct edge
{
    int to;     // 另一种原料
    int make;   // 合成出的药水
};

vector<edge> g[N];

struct node
{
    int v,w;

    friend bool operator<(node a,node b)
    {
        return a.w>b.w;
    }
};

priority_queue<node> q;

void dijkstra()
{
    while(!q.empty())
    {
        int u=q.top().v;
        int d=q.top().w;
        q.pop();

        if(vis[u])
            continue;

        vis[u]=1;

        for(auto e:g[u])
        {
            int v=e.to;
            int c=e.make;

            //另一种原料还没有确定最小花费
            if(!vis[v])
                continue;

            int nd=cost[u]+cost[v];

            if(nd<cost[c])
            {
                cost[c]=nd;
                ans[c]=ans[u]*ans[v];

                q.push({c,cost[c]});
            }
            else if(nd==cost[c])
            {
                ans[c]+=ans[u]*ans[v];
            }
        }
    }
}

int main()
{
    scanf("%d",&n);

    for(int i=0;i<n;i++)
    {
        scanf("%d",&cost[i]);

        //直接购买本身就是一种方案
        ans[i]=1;

        //所有药水都是初始候选点
        q.push({i,cost[i]});
    }

    int a,b,c;

    while(scanf("%d%d%d",&a,&b,&c)==3)
    {
        //a确定时：还需要b，可以合成c
        g[a].push_back({b,c});

        //b确定时：还需要a，可以合成c
        if(a!=b)
            g[b].push_back({a,c});
    }

    dijkstra();

    printf("%d %lld\n",cost[0],ans[0]);

    return 0;
}
