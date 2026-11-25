#include<bits/stdc++.h>
using namespace std;

#define M 500005
#define LOG 20

vector<int> son[M];

int dep[M];
int fa[M][LOG+1];

int n,m,s;

void dfs(int u,int father)
{
    // 1级祖先
    fa[u][0]=father;

    // 深度
    dep[u]=dep[father]+1;

    // 倍增预处理
    for(int j=1;j<=LOG;j++)
    {
        fa[u][j]=fa[fa[u][j-1]][j-1];
    }

    for(auto v:son[u])
    {
        if(v==father)
            continue;

        dfs(v,u);
    }
}

int lca(int a,int b)
{
    // 保证 a 更深
    if(dep[a]<dep[b])
        swap(a,b);

    // --------------------------------
    // 第一步：
    // 让 a 跳到和 b 同一深度
    // --------------------------------
    for(int j=LOG;j>=0;j--)
    {
        if(dep[fa[a][j]]>=dep[b])
        {
            a=fa[a][j];
        }
    }

    // 如果已经重合
    if(a==b)
        return a;


    // --------------------------------
    // 第二步：
    // 两个点一起往上跳
    //
    // 如果跳完后仍然不同，
    // 说明还没到 LCA，可以跳
    // --------------------------------
    for(int j=LOG;j>=0;j--)
    {
        if(fa[a][j]!=fa[b][j])
        {
            a=fa[a][j];
            b=fa[b][j];
        }
    }

    // 此时 a、b 在 LCA 的下一层
    return fa[a][0];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m>>s;

    for(int i=1;i<n;i++)
    {
        int a,b;
        cin>>a>>b;

        son[a].push_back(b);
        son[b].push_back(a);
    }

    // 以 s 为根预处理
    dfs(s,0);

    while(m--)
    {
        int a,b;
        cin>>a>>b;

        cout<<lca(a,b)<<"\n";
    }

    return 0;
}z                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           