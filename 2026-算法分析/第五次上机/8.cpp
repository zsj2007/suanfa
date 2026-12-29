#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=100005;  // 点数组容量
const int MAXE=100005; // 实际存储的有向边数组容量

ll INF=LLONG_MAX/4;
// INF必须大于所有需要表示的合法最短距离

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数，无向图需要存储2m条有向边

int st,go;
int del;
// st: 源点
// go: 目标点，仅求单目标最短路时使用

// ==================== 链式前向星 ====================

struct Bran
{
    int nxt; // 同一起点的下一条边编号
    int to;  // 当前边的终点编号
    ll val;  // 当前边的权值
};

Bran bran[MAXE];

int h[MAXV]; // h[u]：节点u的第一条出边编号
int cnt=0;   // 当前已经存储的有向边数量

// 添加有向边 u -> v，权值为w
void add(int u,int v,ll w)
{
    bran[++cnt].nxt=h[u];
    bran[cnt].to=v;
    bran[cnt].val=w;
    h[u]=cnt;
}

// ==================== Dijkstra ====================

bool vis[MAXV][4];
// vis[u]: 节点u的最短距离是否已经确定

ll dis[MAXV][4];
// dis[u]: 当前找到的从st到u的最短路径长度
// INF表示尚未找到路径

void dijkstra()
{
    // 初始化，支持在同一张图上重复调用
    for(int i=0;i<=n;i++)
    {
        for(int j=0;j<=3;j++)
        {
            dis[i][j]=INF;
            vis[i][j]=false;
        }
    }

    dis[st][0]=0;

    while(true)
    {
        int next=0;
        int k=0;
        // next: 本轮要确定最短距离的节点
        // 利用dis[0]=INF作为哨兵

        // 1. 贪心选择：寻找尚未确定且距离最小的点
        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<=3;j++)
            {
            if(!vis[i][j] && dis[i][j]<dis[next][k])
            {
                next=i;
                k=j;
            }
        }
        }

        // 所有可达节点的最短距离均已确定
        if(next==0)
            break;

        // 确定该节点的最短距离
        vis[next][k]=true;

        // 如果只求st到go的最短路，可以提前退出
        // if(next==go)
        //     break;

        // 2. 遍历next的所有出边，进行松弛
        for(int i=h[next];i;i=bran[i].nxt)
        {
            int to=bran[i].to;
            ll w=bran[i].val;

            // 防止加法溢出或超过INF表示范围
            

            if(dis[to][k]>dis[next][k]+w)
            {
                dis[to][k]=dis[next][k]+w;
            }
            if(k==0)
            {
                if(dis[to][1]>dis[next][0]+w/2)
                dis[to][1]=dis[next][0]+w/2;
                if(dis[to][2]>dis[next][0]+max(1LL*0,w-del))
                dis[to][2]=dis[next][0]+max(1LL*0,w-del);
            }
            if(k==2)
            {
                if(dis[to][3]>dis[next][2]+w/2)
                dis[to][3]=dis[next][2]+w/2;

            }
            if(k==1)
            {
                if(dis[to][3]>dis[next][1]+max(1LL*0,w-del))
                dis[to][3]=dis[next][1]+max(1LL*0,w-del);
            }
        }
    }
}

// ==================== 主函数 ====================

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
    
    cin >> n >> m >> del;

cnt = 0;
fill(h+1, h+n+1, 0);

    for(int i=0;i<m;i++)
    {
        int u,v;
        ll w;

        cin>>u>>v>>w;

       add(u,v,w);
add(v,u,w);
        

        // 如果是无向图，取消下面的注释
        // add(v,u,w);
    }
    st=1;
    dijkstra();

    // 输出源点到所有节点的最短距离
    for(int i=1;i<=n;i++)
    {
         ll maxn=INF;
        for(int j=0;j<=3;j++)
        {
            if(dis[i][j]<maxn)
            {
                maxn=dis[i][j];
            }
        }
        if(maxn==INF)
        cout<<-1<<' ';
        else
        cout<<maxn<<' ';
      

    }
    cout<<'\n';

}

    return 0;
}