#include<bits/stdc++.h>
using namespace std;
#define M 200
vector<vector<int>> vis;
struct Edge{
    int to;
    int nxt;

};
Edge edge[M];
int h[M];
int cnt;
void add(int a,int b);
void build(int a,int b);
int n,m;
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
    vis.assign(n, vector<int>(n, 0));
    build(1,0);
    for(int i=0;i<m;i++){
        vector<int>tmp;
        int k;
        int flag;
        cin >> k;
        for(int j=0;j<k;j++)
        {int x;
            cin >> x;
            tmp.push_back(x);}

        for(int i=1;i<=n;i++)
        {
            for(int j=0;j<tmp.size();j++)
            {
                if(vis[i][tmp[j]]==0)
                {
                    
                    break;
                }
                if(j==(tmp.size()-1))
                {
                    flag=1;
                    cout<<"Yes"<<endl;
                }

            }
        }
        if(flag==0)
        cout<<"No"<<endl;

    }
    return 0;
    
}
void add(int a,int b)
{
    edge[++cnt].to=b;
    edge[cnt].nxt=h[a];
    h[a]=cnt;
}
void build(int a,int b)
{
    vis[a]=vis[b];
    vis[a][a]=1;
    for(int i=h[a];i;i=edge[i].nxt)
    {
        if(edge[i].to==b)
        continue;
        vis[a][edge[i].to]=1;
        build(edge[i].to,a);
    }

}


