#include<bits/stdc++.h>
using namespace std;

const int MAXV=200005; // 最大节点数
const int MAXE=500005; // 最大原图边数，不含反向边
//  边数可能远多于点数


using ll=long long;

const ll INF=LLONG_MAX;

struct Edge
{
    int to;
    int nxt;
    ll cap;
};
//0基
int cnt=1;
int n,m,s,t;
//n是点数，m是边数，s是源点编号，t是汇点编号
Edge edge[2*MAXE+5];

int h[MAXV];
int dep[MAXV];// 节点层数
int cur[MAXV]; // 当前弧
// 添加正向边和反向边
void add(int u,int v,ll c)
{
    edge[++cnt]={v,h[u],c};
    h[u]=cnt;

    edge[++cnt]={u,h[v],0};
    h[v]=cnt;
    m++;
}

// BFS 建立分层图
bool bfs()
{
    fill(dep,dep+n,-1);

    queue<int> qu;
    qu.push(s);
    dep[s]=0;

    while(!qu.empty())
    {
        int u=qu.front();
        qu.pop();

        for(int i=h[u];i;i=edge[i].nxt)
        {
            int v=edge[i].to;

            if(edge[i].cap>0 && dep[v]==-1)
            {
                dep[v]=dep[u]+1;
                qu.push(v);
            }
        }
    }

    return dep[t]!=-1;
}

// DFS 在分层图中增广
ll dfs(int u,ll limit)
{
    if(u==t)
        return limit;

    ll used=0;

    for(int &i=cur[u];i;i=edge[i].nxt)
    {
        int v=edge[i].to;

        if(edge[i].cap>0 && dep[v]==dep[u]+1)
        {
            ll f=dfs(v,min(limit-used,edge[i].cap));

            edge[i].cap-=f;
            edge[i^1].cap+=f;

            used+=f;

            if(used==limit)
                break;
        }
    }

    return used;
}

// Dinic 最大流
ll dinic()
{
    ll ans=0;

    while(bfs())
    {
        // 初始化当前弧
        for(int i=0;i<n;i++)
            cur[i]=h[i];

        ll f;

        while((f=dfs(s,INF))>0)
            ans+=f;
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
        int a,b;
        cin>>a>>b;
        s=0;
        t=a+b+1;
        n=t+1;
        
        //多组时重置
        cnt=1;
        m=0;
        fill(h,h+n,0);//比memset快
        for(int j=1;j<=b;j++)
        {
            int v;
            cin>>v;
            add(a+j,t,v);
        }
        for(int i=1;i<=a;i++)
        {
            add(s,i,1);
            int c;
            cin>>c;
            while(c>0)
            {
                c--;
                int j;
                cin>>j;
                add(i,a+j,1);
            }
        }
        ll ans=dinic();
        if(ans==a)
        cout<<"Yes"<<endl;
        else
        cout<<"No"<<endl;
    }
    return 0;
}