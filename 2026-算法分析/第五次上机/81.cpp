#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int MAXV=500005;  // 点数组容量
const int MAXE=1000005; // 实际存储的有向边数组容量

const ll INF=LLONG_MAX/4;
// INF必须大于所有需要表示的合法最短距离

int n,m;
// n: 顶点数，编号为1~n
// m: 输入边数

int st,go;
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
int del;
// 添加有向边 u -> v，权值为w
void add(int u,int v,ll w)
{
    bran[++cnt].nxt=h[u];
    bran[cnt].to=v;
    bran[cnt].val=w;
    h[u]=cnt;
}

// ==================== 优先队列 ====================

struct node
{
    int po; // 节点编号
    ll di;  // 该节点入堆时的距离快照
    int kk;
    // 按照距离从小到大出堆
    bool operator <(const node& b)const
    {
        return di>b.di;
    }
};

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


    // 小根堆，保存候选节点和距离快照
    // 同一个节点允许多次入堆
    priority_queue<node> qu;

     dis[st][0]=0;
    qu.push({st,0,0});

    while(!qu.empty())
    {
        // 1. 贪心选择：取出当前距离最小的节点
        node a=qu.top();
        qu.pop();
        int next=a.po;
        int k=a.kk;

        // 跳过已经确定最短距离的节点
        // 即跳过之前留下的过期堆元素
        if(vis[next][k])
            continue;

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
                qu.push({to,dis[to][k],k});
            }
            if(k==0)
            {
                if(dis[to][1]>dis[next][0]+w/2)
                {dis[to][1]=dis[next][0]+w/2;
                    qu.push({to,dis[to][1],1});}
                if(dis[to][2]>dis[next][0]+max(1LL*0,w-del))
                {dis[to][2]=dis[next][0]+max(1LL*0,w-del);
                    qu.push({to,dis[to][2],2});}
            }
            if(k==2)
            {
                if(dis[to][3]>dis[next][2]+w/2)
                {dis[to][3]=dis[next][2]+w/2;
                    qu.push({to,dis[to][3],3});}

            }
            if(k==1)
            {
                if(dis[to][3]>dis[next][1]+max(1LL*0,w-del))
                {dis[to][3]=dis[next][1]+max(1LL*0,w-del);
                    qu.push({to,dis[to][3],3});}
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