#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=505; // 点数组容量
const ll INF=LLONG_MAX/4;

// 保守的数值安全条件：
// 2*n*最大边权绝对值 < INF

int n,m;
// n: 顶点数，编号为1~n
// m: 输入的边数

ll dis[MAXV][MAXV];
// dis[i][j]: 当前找到的i到j的最短距离
// INF表示不可达

// 初始化距离矩阵
void init()
{
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            dis[i][j]=(i==j?0:INF);
        }
    }
}

// 添加有向边u->v，权值为w
void add(int u,int v,ll w)
{
    // 取min可以处理重边
    dis[u][v]=min(dis[u][v],w);
}

bool floyd()
{
    // 检测负权自环
    for(int i=1;i<=n;i++)
    {
        if(dis[i][i]<0)
            return false;
    }

    // k: 当前允许作为中间节点的编号上限
    for(int k=1;k<=n;k++)
    {
        // i: 路径起点
        for(int i=1;i<=n;i++)
        {
            // i无法到达k，无需继续枚举j
            if(dis[i][k]==INF)
                continue;

            // j: 路径终点
            for(int j=1;j<=n;j++)
            {
                // k无法到达j
                if(dis[k][j]==INF)
                    continue;

                // 尝试通过k中转
                dis[i][j]=min(dis[i][j],
                              dis[i][k]+dis[k][j]);
            }
        }

        // 检测负权环
        // 每轮检查，避免负权环导致距离不断减小
        for(int i=1;i<=n;i++)
        {
            if(dis[i][i]<0)
                return false;
        }
    }

    return true;
    // true: 全图不存在负权环
    // false: 全图存在负权环
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;

    init();

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll w;

        cin>>u>>v>>w;

        add(u,v,w);

        // 如果是无向图，取消下面的注释
        // add(v,u,w);
    }

    if(!floyd())
    {
        cout<<"Negative Cycle\n";
        return 0;
    }

    // 输出任意两点之间的最短距离
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            if(dis[i][j]==INF)
                cout<<"INF ";
            else
                cout<<dis[i][j]<<' ';
        }

        cout<<'\n';
    }

    return 0;
}