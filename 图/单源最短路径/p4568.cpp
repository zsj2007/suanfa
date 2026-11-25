#include<bits/stdc++.h>
using namespace std;
#define M 500005
struct Edge{
    int to,val,nxt;
    
};
Edge edge[M];
struct Node{
    int m;
    int c_k;
    long long d;
    bool operator < (const Node& a)const{
        return d>a.d;
    };

};
Node node[M];
int cnt,h[M],cnt_k;
int n,m,k;
int s,t;

void add(int a,int b,int va)
{
    edge[++cnt].to=b;
    edge[cnt].nxt=h[a];
    edge[cnt].val=va;
    h[a]=cnt;
}
long long dis[M][15];
bool vis[M][15];
priority_queue<Node>q;

void dijkstra()
{
    memset(dis,0x3f,sizeof(dis));
    dis[s][0]=0;
    q.push({s,0,0});
    while(!q.empty())
    {
        Node tmp=q.top();
        q.pop();
        if(vis[tmp.m][tmp.c_k])
        continue;
        
        
        else
            {
                vis[tmp.m][tmp.c_k]=true;
                
                for(int i=h[tmp.m];i;i=edge[i].nxt)
                {
                    if(dis[edge[i].to][tmp.c_k]>dis[tmp.m][tmp.c_k]+edge[i].val)
                    {
                        dis[edge[i].to][tmp.c_k]=dis[tmp.m][tmp.c_k]+edge[i].val;
                        q.push({edge[i].to,tmp.c_k,dis[edge[i].to][tmp.c_k]});
                        
                    }
                    if((tmp.c_k<k)&&(dis[edge[i].to][tmp.c_k+1]>dis[tmp.m][tmp.c_k]))
                    {
                        dis[edge[i].to][tmp.c_k+1]=dis[tmp.m][tmp.c_k];
                        q.push({edge[i].to,tmp.c_k+1,dis[edge[i].to][tmp.c_k+1]});
                    }
                }
            }
    }


}
int main()
{
ios::sync_with_stdio(0);
cin.tie(0);
cin>>n>>m>>k>>s>>t;
for(int i=0;i<m;i++)
{
    int a,b,c;
    cin>>a>>b>>c;
    add(a,b,c);
    add(b,a,c);
}
dijkstra();
long long ans;
ans=0x3f3f3f3f3f3f;
for(int i=0;i<=k;i++)
{
    ans=min(ans,dis[t][i]);
}
cout<<ans<<endl;
return 0;
}
