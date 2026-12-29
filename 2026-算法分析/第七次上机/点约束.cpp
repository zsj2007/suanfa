#include<bits/stdc++.h>
using namespace std;
//总结一下，边有限制，设置边容量。点经过的次数有限制，拆点设置边容量
const int MAXV=2000; // 最大节点数
const int MAXE=500005; // 最大原图边数，不含反向边
//  边数可能远多于点数


using ll=long long;

const ll INF=LLONG_MAX;
int num[25][505];
int nub[25];
struct Edge
{
    int to;
    int nxt;
    ll cap;//按需选择ll
};
//0基
int cnt=1;
int n,m,s,t;
//n是点数，m是边数，s是源点编号，t是汇点编号
//m会在add()自动统计,s默认0
Edge edge[2*MAXE+5];

int h[MAXV];
int dep[MAXV];// 节点层数
int cur[MAXV]; // 当前弧

int in[25];   // 每层入点的起始编号
int out[25];  // 每层出点的起始编号
// 添加正向边和反向边
//u,v是点编号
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
        nub[0]=a;
        
        
        //多组时重置
       cnt=1;
    m=0;
    n=0;
    fill(h,h+MAXV,0);//比memset快
       
        for(int i=1;i<=a;i++)
        {
            add(s,i,1);
           
            cin>>num[0][i];//1~a
            
            
        }
        out[0]=1;
        
        for(int i=1;i<=b;i++)
        {
        
            cin>>nub[i];
            in[i]=out[i-1]+nub[i-1];
           out[i]=in[i]+nub[i];
           for(int j=1;j<=nub[i];j++)
           {
            cin>>num[i][j];
         
            add(in[i]+j-1,out[i]+j-1,1);
           }
           
          
           for(int k=1;k<=nub[i-1];k++)
           {
            for(int w=1;w<=nub[i];w++)
            {
                if(num[i-1][k]%num[i][w]==0)
                {
                    add(out[i-1]+k-1,in[i]+w-1,1);
                }
            }
        
           }


        }
        n+=1;
        n+=a;
        for(int e=1;e<=b;e++)
        {
            n+=2*nub[e];
        }
        n++;
        t=n-1;
        for(int q=1;q<=nub[b];q++)
        {
            add(out[b]+q-1,t,1);
        }
        ll ans=dinic();
        cout<<ans<<endl;
    }
    return 0;
}