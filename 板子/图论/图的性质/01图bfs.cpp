#include<bits/stdc++.h>
using namespace std;

const int N=1005; // 网格行列容量

int n,m;
// n：行数
// m：列数

string a[N];
// a[x][y]=='0'：可以通过
// a[x][y]=='1'：障碍物

int dis[N][N];
// dis[x][y]：起点到(x,y)的最少步数
// -1表示尚未访问

// 四个移动方向
int dx[4]={-1,1,0,0};
int dy[4]={0,0,-1,1};

int bfs(int sx,int sy,int tx,int ty)
{
    // sx,sy：起点坐标
    // tx,ty：终点坐标

    // 采用0基坐标
    for(int i=0;i<n;i++)
        fill(dis[i],dis[i]+m,-1);

    // 防止起点或终点本身是障碍物
    if(a[sx][sy]=='1'||a[tx][ty]=='1')
        return -1;

    queue<pair<int,int>> qu;

    dis[sx][sy]=0;
    qu.push({sx,sy});

    while(!qu.empty())
    {
        auto [x,y]=qu.front();
        qu.pop();

        // 到达终点
        if(x==tx && y==ty)
            return dis[x][y];

        // 遍历四个相邻格子
        for(int k=0;k<4;k++)
        {
            int nx=x+dx[k];
            int ny=y+dy[k];

            // 1. 判断是否越界
            if(nx<0 || nx>=n || ny<0 || ny>=m)
                continue;

            // 2. 判断是否为障碍物或已访问
            if(a[nx][ny]=='1' || dis[nx][ny]!=-1)
                continue;

            // 3. 更新最短距离
            dis[nx][ny]=dis[x][y]+1;

            // 4. 新节点入队
            qu.push({nx,ny});
        }
    }

    return -1; // 终点不可达
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>m;

    for(int i=0;i<n;i++)
        cin>>a[i];

    cout<<bfs(0,0,n-1,m-1)<<'\n';

    return 0;
}