#include <iostream>
#include <queue>
#include <cstring>
using namespace std;

#define MAXN 1005

// 方向一样
int dx[] = {-1,1,0,0};
int dy[] = {0,0,-1,1};

int maze[MAXN][MAXN];
int vis[MAXN][MAXN];
int step[MAXN][MAXN];
int n;

// 用 pair 存坐标 (x,y)
typedef pair<int,int> pii;

// BFS 核心（C++ 版）
int bfs(int sx,int sy,int ex,int ey)
{
    memset(vis,0,sizeof(vis));
    memset(step,0,sizeof(step));
    
    queue<pii> q;  // STL 队列！不用手写！
    q.push({sx,sy});
    vis[sx][sy] = 1;
    
    while(!q.empty())
    {
        auto now = q.front();
        q.pop();
        
        int x = now.first;
        int y = now.second;
        
        if(x == ex && y == ey)
            return step[x][y];
        
        for(int i=0;i<4;i++)
        {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            if(nx >=1 && nx <=n && ny >=1 && ny <=n 
               && maze[nx][ny]==0 && !vis[nx][ny])
            {
                vis[nx][ny] = 1;
                step[nx][ny] = step[x][y]+1;
                q.push({nx,ny});
            }
        }
    }
    return -1;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    int r1,c1,r2,c2;
    cin >> n;
    cin >> r1 >> c1 >> r2 >> c2;
    
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            cin >> maze[i][j];
    
    cout << bfs(r1,c1,r2,c2) << endl;
    return 0;
}
