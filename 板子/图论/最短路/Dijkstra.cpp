#include<bits/stdc++.h>
using namespace std;
#define M 500005
const int inf=2147483647;
int cnt;
int h[M];
struct Bran
{
    int nxt;
    int to;
    int val;
};
Bran bran[M];
void add(int a,int b,int c){
    bran[++cnt].nxt=h[a];
    bran[cnt].to=b;
    bran[cnt].val=c;
    h[a]=cnt;
}
//链式前向星
bool vis[M];
int st,go;
int n,m;
int dis[M];
void dijkstra()
{
    for(int i=0;i<=n;i++)
    {
        dis[i]=inf;
    }
    dis[st]=0;
    while(true)
    {
        int next=0;//下一个松弛的点,是没有访问过的dis最小的点
        for(int i=1;i<=n;i++)
        {
            if(!vis[i]&&dis[next]>dis[i])
            next=i;
        }
        if(next==0)
        break;//所有点都松弛过
        else
        {
            vis[next]=1;
            for(int i=h[next];i;i=bran[i].nxt)
            {
                int to=bran[i].to;
                if(dis[to]>1LL*dis[next]+bran[i].val)
                {
                    dis[to]=dis[next]+bran[i].val;
                }
            }
        }

    }
}
int main()
{
    cin>>n>>m>>st;
    for(int i=0;i<m;i++)
    {
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
    }
    dijkstra();
    return 0;
}

struct node{
    int po,di;
    bool operator <(const node& b)const{
        return di>b.di;
    }
};
priority_queue<node> qu;
void dijkstra()
{
    for(int i=0;i<=n;i++)
    {
    dis[i]=inf;
    }
    dis[st]=0;
    node tmp;
    tmp.po=st;
    tmp.di=0;
    qu.push(tmp);
    while(!qu.empty())
    {
        int next=qu.top().po;
        qu.pop();
        if(vis[next])
        continue;
        else
        {
        vis[next]=1;
         for(int i=h[next];i;i=bran[i].nxt)
            {
                int to=bran[i].to;
                if(dis[to]>1LL*dis[next]+bran[i].val)
                {
                    dis[to]=dis[next]+bran[i].val;
                     tmp.po=bran[i].to;
                tmp.di=dis[to];
                qu.push(tmp);//松弛成功才入
                }
               
            }
        }
    }
}


