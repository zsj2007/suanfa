#include<bits/stdc++.h>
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
vector<int>ans;
int n,m;
int sum;
int vis[M];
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
    add(b,a);
   

}
for(int i=1;i<=n;i++)
{
    if(dfn[i]==0)
    tarjin(i,0);
    
}
sort(ans.begin(),ans.end());
int length=ans.size();
cout<<length<<endl;
for(int i=1;i<=ans.size();i++)
{
    cout<<ans[i-1]<<" ";
}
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
   
    int child=0;
    dfn[pos]=low[pos]=++timer;
    for(int i=h[pos];i;i=edge[i].nxt)
    {
        if(i==(r_edge^1))
        continue;
        if(dfn[edge[i].to]==0)
    {   
        tarjin(edge[i].to,i);
        child++;
      low[pos]=min(low[pos],low[edge[i].to]);
        if(low[edge[i].to]>=dfn[pos]&&(vis[pos]==0&&r_edge!=0))
        {
            ans.push_back(pos);
            vis[pos]=1;
        }
        if(r_edge==0&&vis[pos]==0)
        {
            if(child>=2)
            {
                ans.push_back(pos);
            vis[pos]=1;
            }
        }
    }
    else
    {
        low[pos]=min(low[pos],dfn[edge[i].to]);
    }
    }
}

