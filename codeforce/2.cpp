#include<bits/stdc++.h>
using namespace std;
#define M 500005
struct Br{
    int to;
    int nxt;
    
};
Br br[M];
int cnt;
int h[M];
int n,m;
int d[M];
int shou[M];
void dfs(int a,int b)
{
    for(int i=h[b];i;i=br[i].nxt)
    {
        int t=br[i].to;
        if(t==a)
        {
            continue;
        }
        if(d[t]==-1)
    {
    d[t]=d[b]^1;
    dfs(b,t);
    }
    else if(d[t]==d[b])
{
    cout<<"NO\n";
    exit(0);
}
    }
}
queue<pair<int,int>> qu;
void bfs()
{
    while(!qu.empty())
    {
        int a=qu.front().first;
        int b=qu.front().second;
        qu.pop();
        for(int i=h[b];i;i=br[i].nxt)
    {
        int t=br[i].to;
        if(t==a)
        {
            continue;
        }
        if(d[t]==-1)
    {
    d[t]=d[b]^1;
    qu.push({b,t});}
        else if(d[t]==d[b])
{
    cout<<"NO\n";
    exit(0);
}


    }
    
}
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    memset(d,-1,sizeof(d));
    for(int i=0;i<m;i++)
    {
        int a,b;
        cin>>a>>b;
        shou[i]=a;
        br[++cnt].to=b;
        br[cnt].nxt=h[a];
        h[a]=cnt;
        br[++cnt].to=a;
        br[cnt].nxt=h[b];
        h[b]=cnt;
    }
    d[1]=1;
    dfs(0,1);
    cout<<'Y'<<'E'<<'S'<<endl;
    for(int i=0;i<m;i++)
    {
        cout<<d[shou[i]];
    }
    return 0;

    
}