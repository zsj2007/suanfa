#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=500005;   // 点数组容量
const int MAXE=1000005;  // 实际存储的有向边容量
const ll INF=LLONG_MAX/4;

// 必须保证 n * 最大边权绝对值 < INF

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数

int st,go;
// st: 源点
// go: 目标点，按需使用

// ==================== 链式前向星 ====================

struct Bran
{
    int nxt; // 同一起点的下一条边编号
    int to;  // 当前边的终点
    ll val;  // 当前边的边权，允许为负
};

Bran bran[MAXE];

int h[MAXV]; // 节点第一条出边编号
int cnt=0;   // 实际存储的有向边数量

void add(int u,int v,ll w)
{
    bran[++cnt].nxt=h[u];
    bran[cnt].to=v;
    bran[cnt].val=w;
    h[u]=cnt;
}

// ==================== SPFA ====================

ll dis[MAXV];
// dis[u]: 当前找到的从st到u的最短距离

bool inq[MAXV];
// inq[u]: 节点u当前是否在队列中
// 注意：不是是否已经确定最短距离

int step[MAXV];
// step[u]: 当前距离对应的路径经过了多少条边
// 用于检测负权环

bool spfa()
{
    fill(dis+1,dis+n+1,INF);
    fill(inq+1,inq+n+1,false);
    fill(step+1,step+n+1,0);

    queue<int> qu;
    // 保存需要继续松弛出边的节点

    dis[st]=0;
    step[st]=0;

    qu.push(st);
    inq[st]=true;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        // u已经出队，之后可以再次入队
        inq[u]=false;

        // 遍历u的所有出边
        for(int i=h[u];i;i=bran[i].nxt)
        {
            int v=bran[i].to;
            ll w=bran[i].val;

            // u一定是可达节点
            // 尝试进行松弛
            if(dis[v]>dis[u]+w)
            {
                dis[v]=dis[u]+w;

                // 更新当前路径的边数
                step[v]=step[u]+1;

                // 检测源点可达的负权环
                if(step[v]>=n)
                    return false;

                // 松弛成功且当前不在队列中
                if(!inq[v])
                {
                    qu.push(v);
                    inq[v]=true;
                }
            }
        }
    }

    return true;
    // true: 不存在源点可达的负权环
    // false: 存在源点可达的负权环
}

// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>st;

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll w;

        cin>>u>>v>>w;

        add(u,v,w);

        // 无向图取消下面的注释
        // add(v,u,w);
    }

    if(!spfa())
    {
        cout<<"Negative Cycle\n";
        return 0;
    }

    for(int i=1;i<=n;i++)
    {
        if(dis[i]==INF)
            cout<<"INF ";
        else
            cout<<dis[i]<<' ';
    }

    cout<<'\n';

    return 0;
}