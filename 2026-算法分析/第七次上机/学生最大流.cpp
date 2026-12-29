#include<bits/stdc++.h>
using namespace std;

#define M 200005

using ll=long long;

struct Edge
{
    int to;
    int nxt;
    ll cap;//目前这条边剩余容量
};

Edge edge[2*M];
int h[M];
int cnt=1;//后面i与i^1互为正反向边,所以必须从1开始
int s,t;
/*
s是源点，t是汇点
*/
int pre[M];
//记录前驱边编号
ll flow[M];
//记录当前这条边的瓶颈容量

// 添加一条有向边，同时建立反向残量边
void add(int u,int v,ll c)
{
    // 正向边
    edge[++cnt]={v,h[u],c};
    h[u]=cnt;

    // 反向边
    edge[++cnt]={u,h[v],0};
    h[v]=cnt;
}

// BFS 寻找一条增广路
ll bfs()
{
    memset(pre,0,sizeof(pre));

    queue<int> qu;

    qu.push(s);
    pre[s]=-1;
    flow[s]=LLONG_MAX;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            // 已经访问过
            if(pre[v]!=0)
                continue;

            // 没有剩余容量
            if(edge[i].cap<=0)
                continue;

            pre[v]=i;

            // 当前路径的瓶颈容量
            flow[v]=min(flow[u],edge[i].cap);

            if(v==t)
                return flow[v];

            qu.push(v);
        }
    }

    return 0;
}

ll EK()
{
    ll ans=0;

    while(true)
    {
        ll delta=bfs();

        if(delta==0)
            break;

        ans+=delta;

        // 从汇点沿着 pre[] 回溯到源点
        for(int v=t;v!=s;)
        {
            int i=pre[v];

            // 正向残量减少
            edge[i].cap-=delta;

            // 反向残量增加
            edge[i^1].cap+=delta;

            // 回到上一节点
            v=edge[i^1].to;
        }
    }

    return ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    while(T>0)
    {
        T--;
        int n,m;
        cin>>n>>m;
        s=0;
        t=n+m+1;
        //多组时重置
        cnt=1;
        fill(h,h+t+1,0);//比memset快
        for(int j=1;j<=m;j++)
        {
            int v;
            cin>>v;
            add(n+j,t,v);
        }
        for(int i=1;i<=n;i++)
        {
            add(s,i,1);
            int c;
            cin>>c;
            while(c>0)
            {
                c--;
                int j;
                cin>>j;
                add(i,n+j,1);
            }
        }
        ll ans=EK();
        if(ans==n)
        cout<<"Yes"<<endl;
        else
        cout<<"No"<<endl;
    }
    return 0;
}