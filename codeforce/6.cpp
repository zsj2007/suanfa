#include<bits/stdc++.h>
using namespace std;
#define M 200005
long long n[M],p[M];
long long num[M];
int cnt;
struct Edge{
    int to;
    int nxt;
};
Edge edge[M];
int h[M];
int N;
int flag[M];
long long ans;
void dfs(int a,int b)
{
   
    for(int i=h[a];i;i=edge[i].nxt)
    {
        int t=edge[i].to;
        if(t==b)
        {
            continue;
        }
        flag[a]=1;
        dfs(t,a);
        n[a]=max(n[a],n[t]);
        p[a]=max(p[a],p[t]);
    }
    if(flag[a]==1)
    {

    
    long long tmp=p[a]-n[a]+num[a];
    if(tmp>0)
    {
        n[a]+=tmp;
    }
    else{
        p[a]-=tmp;
    }
    return;
    }
    else{
        if(num[a]>0)
        {
            n[a]=num[a];
        }
        else
        {
            p[a]=(-num[a]);
        }
        return;

    }

}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>N;
    for(int i=0;i<N-1;i++)
    {
        int a,b;
        cin>>a>>b;
        edge[++cnt].to=b;
        edge[cnt].nxt=h[a];
        h[a]=cnt;
        edge[++cnt].to=a;
        edge[cnt].nxt=h[b];
        h[b]=cnt;

    }
    for(int i=1;i<=N;i++)
    {
        cin>>num[i];
    }
    dfs(1,0);
    ans=p[1]+n[1];
    cout<<ans<<endl;
    return 0;


    
}
