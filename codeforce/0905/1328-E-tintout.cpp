#include<bits/stdc++.h>
using namespace std;
#define M 500005

struct Edge{
    int to;
    int nxt;

};
Edge edge[M];
int h[M];
int cnt;
void add(int a,int b);
void dfs(int a);
void query(vector<pair<int,int>> a);
int fa[M],dep[M];
queue<int>dq;
int n,m;
int timer;
int tin[M],tout[M];
int main()
{
ios::sync_with_stdio(0);
cin.tie(0);
    cin>>n>>m;
    for(int i=0;i<n-1;i++)
    {
        int a,b;
        cin>>a>>b;
        add(a,b);
        add(b,a);
    }
      dfs(1);
    for(int i=0;i<m;i++){
        
        int k;
        vector<pair<int,int>>tmp;
        cin >> k;
        int flag=0;
        for(int j=0;j<k;j++)
        {   int x;
            cin >> x;
             if(x != 1)
                x = fa[x];
            tmp.push_back({x,dep[x]});}
        sort(tmp.begin(),tmp.end(),[](const pair<int,int> & a,const pair<int,int> & b)
        {
            return a.second>b.second;
        });
        query(tmp);

       
    }
    return 0;
    
}
void add(int a,int b)
{
    edge[++cnt].to=b;
    edge[cnt].nxt=h[a];
    h[a]=cnt;
}
void dfs(int a)
{
    tin[a]=timer++;
    if(a==1)
    {
        fa[a]=0;
        dep[a]=1;
    }
   
    
    for(int i=h[a];i;i=edge[i].nxt)
    {
        int c=edge[i].to;
        if(c==fa[a])
        continue;
        
        fa[c]=a;
        dep[c]=dep[a]+1;
        dfs(c);

    }
    tout[a]=timer++;
    }

void query(vector<pair<int,int>> a)
{
  
  
    int in=tin[a[0].first];
    int out=tout[a[0].first];
    for(int i=1;i<a.size();i++)
    {
        if(in<tin[a[i].first]||out>tout[a[i].first])
        {cout<<"No"<<endl;
        return;}
        
    }
    
    cout<<"Yes"<<endl;

}



