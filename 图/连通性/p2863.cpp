/*#include<bits/stdc++.h>
using namespace std;
#define M 1000005
struct Edge{
    int to,nxt;
};
Edge edge[M];
int h[M],timer;
int dfn[M];
int low[M];
int cnt=1;
void add(int a,int b);
void tarjin(int pos,int r_edge);

int n,m;
int sum;
int vis[M];
int ans[M];
int ans1;
int main()
{
ios::sync_with_stdio(0);
cin.tie(0);

cin>>n>>m;
for(int i=0;i<m;i++)
{
    int a,b;
    cin>>a>>b;
    add(a,b);
    
   

}
for(int i=1;i<=n;i++)
{
    if(dfn[i]==0)
    tarjin(i,0);
    
}
for(int i=1;i<=n;i++)
{
    ans[low[i]]++;
    if(vis[low[i]]==0&&ans[low[i]]>=2)
    {
        ans1++;
        vis[low[i]]=1;
    }

}
cout<<ans1<<endl;


return 0;
}


void add(int a,int b)
{
    edge[++cnt].to=b;
    edge[cnt].nxt=h[a];
    h[a]=cnt;

}


void tarjin(int pos,int r_edge)
{
   
    dfn[pos]=low[pos]=++timer;
    for(int i=h[pos];i;i=edge[i].nxt)
    {
        
        if(dfn[edge[i].to]==0)
    {   
        tarjin(edge[i].to,i);
        low[pos]=min(low[pos],low[edge[i].to]);
        
        
    }
    else
    {
        low[pos]=min(low[pos],dfn[edge[i].to]);
    }
    }
}
*/
#include<bits/stdc++.h>
using namespace std;

#define M 1000005

struct Edge
{
    int to, nxt;
};

Edge edge[M];

int h[M], cnt = 1;

int dfn[M], low[M], timer;

int st[M], top;
bool in_stack[M];

int n, m;
int ans;

void add(int a, int b)
{
    edge[++cnt].to = b;
    edge[cnt].nxt = h[a];
    h[a] = cnt;
}

void tarjan(int pos)
{
    // 第一次访问
    dfn[pos] = low[pos] = ++timer;

    // 入栈
    st[++top] = pos;
    in_stack[pos] = true;

    for(int i = h[pos]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;

        // 1. 没访问过
        if(dfn[v] == 0)
        {
            tarjan(v);

            low[pos] = min(low[pos], low[v]);
        }

        // 2. 访问过，并且还在栈里
        else if(in_stack[v])
        {
            low[pos] = min(low[pos], dfn[v]);
        }

        // 3. 访问过，但是已经出栈
        // 什么都不做
    }


    // pos 是一个 SCC 的根
    if(low[pos] == dfn[pos])
    {
        int size = 0;

        while(true)
        {
            int x = st[top--];

            in_stack[x] = false;
            size++;

            if(x == pos)
                break;
        }

        // 如果题目要求统计至少两个点的 SCC
        if(size >= 2)
            ans++;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for(int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        add(a, b);
    }

    for(int i = 1; i <= n; i++)
    {
        if(dfn[i] == 0)
            tarjan(i);
    }

    cout << ans << '\n';

    return 0;
}
