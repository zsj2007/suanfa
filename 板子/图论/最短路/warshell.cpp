#include<bits/stdc++.h>
using namespace std;

const int MAXV=505; // 点数组容量

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数

bool reach[MAXV][MAXV];
// reach[i][j]: 节点i是否能够到达节点j

void init()
{
    for(int i=1;i<=n;i++)
    {
        fill(reach[i]+1,reach[i]+n+1,false);

        // 允许长度为0的路径
        reach[i][i]=true;
    }
}

// 添加有向边u->v
void add(int u,int v)
{
    reach[u][v]=true;
}

void warshall()
{
    // k: 当前允许使用的中间节点
    for(int k=1;k<=n;k++)
    {
        // i: 起点
        for(int i=1;i<=n;i++)
        {
            // i无法到达k，无需枚举j
            if(!reach[i][k])
                continue;

            // j: 终点
            for(int j=1;j<=n;j++)
            {
                reach[i][j]|=reach[k][j];
            }
        }
    }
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

        cin>>u>>v;

        add(u,v);

        // 如果是无向图，取消下面的注释
        // add(v,u);
    }

    warshall();

    // 输出任意两个节点是否可达
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            cout<<reach[i][j]<<' ';
        }

        cout<<'\n';
    }

    return 0;
}