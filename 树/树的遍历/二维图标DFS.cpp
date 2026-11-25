#include <stdio.h>
#include <string.h>

#define MAXN 1005

// 上下左右
int dx[] = {-1,1,0,0};
int dy[] = {0,0,-1,1};

int maze[MAXN][MAXN];
int vis[MAXN][MAXN];
int n;

// DFS：从(x,y)走到(ex,ey)，找到返回1，找不到返回0
int dfs(int x, int y, int ex, int ey)
{
    // 边界、墙、已经走过 → 直接回溯
    if(x < 1 || x > n || y < 1 || y > n || maze[x][y] == 1 || vis[x][y] == 1)
    {
        return 0;
    }

    // 到达终点
    if(x == ex && y == ey)
    {
        return 1;
    }

    // 标记已访问
    vis[x][y] = 1;

    // 四个方向深度优先搜索
    if( dfs(x-1, y, ex, ey) ) return 1;
    if( dfs(x+1, y, ex, ey) ) return 1;
    if( dfs(x, y-1, ex, ey) ) return 1;
    if( dfs(x, y+1, ex, ey) ) return 1;

    // 走不通，回溯（可选）
    return 0;
}

int main()
{
    int r1,c1,r2,c2;
    scanf("%d",&n);
    scanf("%d%d%d%d",&r1,&c1,&r2,&c2);

    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            scanf("%d",&maze[i][j]);

    memset(vis,0,sizeof(vis));
    int ok = dfs(r1,c1,r2,c2);

    if(ok) printf("能走到终点\n");
    else   printf("走不通\n");

    return 0;
}
