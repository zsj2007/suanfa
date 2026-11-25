#include<bits/stdc++.h>
using namespace std;
#define M 500005
#define INF 1005

int dis[M],vis[M],h[M],cnt;
struct Edge{
    int to,nxt,val;
};
Edge edge[M];
long long ans;
int n,m;
void add(int a,int b,int va)
{
    if(va==0)
    {
        if(a!=b)
        {
            edge[++cnt].val=m;
            edge[cnt].to=b;
            edge[cnt].nxt=h[a];
            h[a]=cnt;
               }
        else{
            edge[++cnt].val=0;
            edge[cnt].to=b;
            edge[cnt].nxt=h[a];
            h[a]=cnt;
        }
    }
    else if(va>m)
    {
        edge[++cnt].val=m;
            edge[cnt].to=b;
            edge[cnt].nxt=h[a];
            h[a]=cnt;
    }
    else{
        edge[++cnt].val=va;
            edge[cnt].to=b;
            edge[cnt].nxt=h[a];
            h[a]=cnt;
    }

}
void prim()
{
    for(int i=1;i<=n;i++)
    {
        dis[i]=INF;
    }
    
    ans=m;
    dis[0]=INF,dis[1]=0;
    for(int i=1;i<=n;i++)
    {

    
    
    int a=0;
    for(int i=1;i<=n;i++)
    {
        if(!vis[i]&&dis[i]<dis[a])
        {
            a=i;
        }
    }
    if(a==0)
    break;
    vis[a]=1;
    ans+=dis[a];
    for(int i=h[a];i;i=edge[i].nxt)
    {
        int q=edge[i].to;
        int w=edge[i].val;
        dis[q]=min(dis[q],w);
    }
}
}

    int main()
    {
        cin>>m>>n;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                int z;
                cin>>z;
                add(i,j,z);
                add(j,i,z);
            }
            

        }
        prim();
        cout<<ans<<endl;
        return 0;

    }


