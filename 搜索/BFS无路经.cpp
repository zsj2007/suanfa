#include <bits/stdc++.h>
using namespace std;

const int N = 1005;
int n;
int sx, sy, ex, ey;            // 起点 (sx,sy)，终点 (ex,ey)
int maze[N][N];                // 迷宫：0可通行，1障碍
int dist[N][N];                // 距离数组，-1表示未访问

// 四个方向：上、下、左、右
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int bfs() {
    // 1. 初始化距离数组为 -1（未访问）
    memset(dist, -1, sizeof(dist));
    
    // 2. 队列，起点入队
    queue<pair<int, int>> q;
    q.push({sx, sy});
    dist[sx][sy] = 0;          // 起点距离为 0
    
    // 3. BFS 主循环
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        
        // 如果当前是终点，直接返回距离
        if (x == ex && y == ey) {
            return dist[x][y];
        }
        
        // 遍历四个方向
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            
            // 检查：是否越界？是否障碍？是否已访问？
            if (nx < 1 || nx > n || ny < 1 || ny > n) continue;
            if (maze[nx][ny] == 1) continue;
            if (dist[nx][ny] != -1) continue;
            
            // 新格子入队，距离 = 当前距离 + 1
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    
    // 队列为空还没到终点 → 不可达
    return -1;
}

int main() {
    cin >> n;
    cin >> sx >> sy >> ex >> ey;
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> maze[i][j];
        }
    }
    
    cout << bfs() << endl;
    return 0;
}