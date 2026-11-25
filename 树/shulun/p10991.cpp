#include<bits/stdc++.h>
using namespace std;
#define M 305
struct node{
    int nod;
    int lg;
};
vector<node>son[M];
int flag[M];
int mxd,mxd1,tar,tar1;
int fa[M];
int h[M];
int n,s;
vector<int>path;
int dis[M];
int d[M];
int wai[M];
void dfs(int m,int fa,int now);
void dfs1(int m,int fa1,int now);
void dfs_branch(int m,int fa,int leng,int &mx);
int main()
{
    cin>>n>>s;
    for(int i=1;i<n;i++)
    {
        int x,y,z;
        cin>>x>>y>>z;
        son[x].push_back({y,z});
        son[y].push_back({x,z});

    }
    mxd=0;
    dfs(1,0,0);
    mxd1=0;
    dfs1(tar,0,0);
    int k = tar1;

while(1)
{
    path.push_back(k);
    flag[k] = 1;

    if(k == tar)
        break;

    k = fa[k];
}
    for(int j=0;j<path.size();j++)
    {
        d[j]=dis[path[j]];
    }
    for(int j=1;j<=path.size();j++)
    {
        int mx=0;
        dfs_branch(path[j-1],0,0,mx);
        h[j-1]=mx;
    }

   int ans = 1e9;

    for(int l =0; l < path.size(); l++)
    {
        // 当前 [l,r] 内最大的树枝高度
        int mx = 0;

        for(int r = l; r < path.size(); r++)
        {
            // 核长度不能超过 s
            if(d[l] - d[r] > s)
                break;

            // 加入 path[r] 挂出去的树枝
            mx = max(mx, h[r]);


            // 左侧最远点 A 到核的距离
            int left = d[r];

            // 右侧最远点 B 到核的距离
            int right = d[0] - d[l];

            // 核内部最深的树枝
            int branch = mx;


            // 当前核的偏心距
            int now =
                max({
                    left,
                    right,
                    branch
                });


            // 所有核中取最小
            ans = min(ans, now);
        }
    }


    cout << ans << endl;

    return 0;



    
}
void dfs(int m,int fa,int now)
{
    if(now>mxd)
    {
        mxd=now;
        tar=m;
    }
 
    for(int i=0;i<son[m].size();i++)
    {
        if(son[m][i].nod==fa)
        continue;
        dfs(son[m][i].nod,m,now+son[m][i].lg);
    }
}
void dfs1(int m,int fa1,int now)
{
    fa[m]=fa1;
    dis[m]=now;
    if(now>mxd1)
    {
        mxd1=now;
        tar1=m;
    }

    for(int i=0;i<son[m].size();i++)
    {
        if(son[m][i].nod==fa1)
        continue;
        dfs1(son[m][i].nod,m,now+son[m][i].lg);
    }
    
}
void dfs_branch(int m,int fa,int now,int &mx)
{
    mx=max(mx,now);
    for(auto i:son[m])
    {
        if(i.nod==fa)
        {
            continue;
        }
        if(flag[i.nod])
        continue;
        dfs_branch(i.nod,m,now+i.lg,mx);
    }
}