#include <bits/stdc++.h>
using namespace std;

const int N = 1005;
int n;
int sx, sy, ex, ey;
int maze[N][N];
int dist[N][N];                 // 距离数组，-1 表示未访问
pair<int, int> pre[N][N];       // 前驱节点：记录 (x,y) 是从哪个格子走来的

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

void bfs() {
    // 1. 初始化
    memset(dist, -1, sizeof(dist));
    queue<pair<int, int>> q;
    q.push({sx, sy});
    dist[sx][sy] = 0;
    pre[sx][sy] = {-1, -1};     // 起点的前驱设为 -1（表示没有）

    // 2. BFS 主循环
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();

        // 到达终点，直接返回
        if (x == ex && y == ey) return;

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx < 1 || nx > n || ny < 1 || ny > n) continue;
            if (maze[nx][ny] == 1) continue;
            if (dist[nx][ny] != -1) continue;

            dist[nx][ny] = dist[x][y] + 1;
            pre[nx][ny] = {x, y};           // 记录前驱：从 (x,y) 走到了 (nx,ny)
            q.push({nx, ny});
        }
    }
}

int main() {
    cin >> n;
    cin >> sx >> sy >> ex >> ey;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> maze[i][j];
        }
    }

    // 起点或终点是障碍
    if (maze[sx][sy] == 1 || maze[ex][ey] == 1) {
        cout << -1 << endl;
        return 0;
    }

    // 起点就是终点
    if (sx == ex && sy == ey) {
        cout << 0 << endl;
        cout << sx << " " << sy << endl;
        return 0;
    }

    bfs();

    // 如果终点没被访问到 → 不可达
    if (dist[ex][ey] == -1) {
        cout << -1 << endl;
        return 0;
    }

    // 倒着推回路径（从终点 → 起点）
    vector<pair<int, int>> path;
    int x = ex, y = ey;
    while (x != -1 && y != -1) {
        path.push_back({x, y});
        auto [px, py] = pre[x][y];
        x = px;
        y = py;
    }

    // 现在 path 里是：终点 → ... → 起点，需要反转
    reverse(path.begin(), path.end());

    // 输出
    cout << path.size() - 1 << endl;     // 步数
    for (auto& p : path) {
        cout << p.first << " " << p.second << endl;
    }

    return 0;
}