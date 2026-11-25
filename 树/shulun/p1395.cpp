#include<bits/stdc++.h>
using namespace std;
#define M 50005
vector<int>son[M];
int si_ze[M];
long long siz[M];
long long ans;
void dfs(int so,int fa);
void su(int u,int fa);
void fi_ce(int so,int fa);
int n;
int center;
int best=1e9;
int main()
{
    cin>>n;
    for(int i=1;i<n;i++)
    {
        int a,b;
        cin>>a>>b;
        son[a].push_back(b);
        son[b].push_back(a);
    }
    for(int i=1;i<=n;i++)
    {
        si_ze[i]=1;
    }
    
    dfs(1,0);
    fi_ce(1,0);
    su(center,0);
    cout<<center<<" "<<ans<<endl;
    return 0;
}
void dfs(int so,int fa)
{
    
   for(auto v:son[so])
   {
    if(v==fa)
    continue;
    dfs(v,so);
    si_ze[so]+=si_ze[v];
   }
    
} 
void fi_ce(int so,int fa)
{
    int mx=0;
    for(auto v:son[so])
    {
        if(v==fa)
        continue;
        mx=max(mx,si_ze[v]);
        
    }
    mx=max(n-si_ze[so],mx);
    if(mx<best)
    {
        center=so;
        best=mx;
    }
    else if(mx==best)
    {
        center=min(center,so);
    }
    for(auto v:son[so])
    {
         if(v==fa)
        continue;
        fi_ce(v,so);
    }
}
void su(int u,int fa)
{

    
    for(auto v:son[u])
    {

        if(v==fa)
        continue;
        else{
            siz[v]=siz[u]+1;
            ans+=siz[v];
            su(v,u);
        }
    }

}