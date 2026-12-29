#include<bits/stdc++.h>
using namespace std;
//字典序升序，并判断环
const int MAXV=100005;
const int MAXE=200005;

struct Bran
{
    int to;
    int nxt;
};

Bran bran[MAXE];

int h[MAXV];
int indeg[MAXV]; // 入度
int id[MAXV];    // 拓扑序
int cnt,idx;
int n,m;

void add(int u,int v)
{
    bran[++cnt].to=v;
    bran[cnt].nxt=h[u];
    h[u]=cnt;

    indeg[v]++;
}

bool kahn()
{
   priority_queue<int,vector<int>,greater<int>> qu;
    idx=0;

    // 所有入度为0的节点入队
    for(int i=1;i<=n;i++)
    {
        if(indeg[i]==0)
            qu.push(i);
    }

    while(!qu.empty())
    {
        int u=qu.top();
        qu.pop();

        id[++idx]=u;

        // 删除u的所有出边
        for(int i=h[u];i;i=bran[i].nxt)
        {
            int v=bran[i].to;

            indeg[v]--;

            if(indeg[v]==0)
                qu.push(v);
        }
    }

    // 判断是否存在环
    return idx==n;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;

    for(int i=0;i<m;i++)
    {
        int u,v;
        cin>>u>>v;
        add(u,v);
    }

    if(!kahn())
    {
        cout<<"No\n";
        return 0;
    }
    else
    cout<<"Yes"<<endl;
     for(int i=1;i<=idx;i++)
        cout<<id[i]<<' ';

   

    return 0;
}