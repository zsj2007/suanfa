#include<bits/stdc++.h>
using namespace std;
#define M 200005
int fa[M];
vector<vector<int>> col(M);
int ans;
int find(int a)
{
    int root=a;
    while(fa[root]!=root)
        root=fa[root];
    while(fa[a]!=a)
    {
        int p=fa[a];
        fa[a]=root;
        a=p;
    }
    return root;
}
void join(int a,int b)
{
    if(find(a)!=find(b))
    {
        fa[find(a)]=find(b);
        ans++;
        return;
    }
    else
    return;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
        int n,m;
        cin>>n>>m;
        ans=0;
        col.assign(n+1, vector<int>());
        memset(fa,0,sizeof(fa));
        for(int i=0;i<n;i++)
        {
            fa[i]=i;
        }
        for(int i=0;i<n;i++)
        {
            int a;
            cin>>a;
            col[a].push_back(i);
        }
        for(int i=0;i<m;i++){
            int u,v;
            cin>>u>>v;
            join(u-1,v-1);
        }
        ans=0;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<col[i].size();j++)
            {
                join(col[i][0],col[i][j]);
            }
        }
        cout<<ans<<endl;


    }
    return 0;
}