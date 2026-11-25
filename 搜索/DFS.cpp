#include <bits/stdc++.h>
using namespace std;

const int N = 1005;
int n;
int sx, sy, ex, ey;         // 起点、终点
int maze[N][N];             // 迷宫
bool visited[N][N];         // 访问标记
bool found = false;         // 是否已找到路径

int dx[] = {-1, 1, 0, 0};   // 上、下、左、右
int dy[] = {0, 0, -1, 1};

// 用 vector 存储路径坐标
vector<pair<int, int>> path;

void dfs(int x, int y) {
    // 标记已访问，加入路径
    visited[x][y] = true;
    path.push_back({x, y});

    // 到达终点
    if (x == ex && y == ey) {
        found = true;
        return;
    }

    // 遍历四个方向
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];

        // 越界检查
        if (nx < 1 || nx > n || ny < 1 || ny > n) continue;
        // 障碍检查
        if (maze[nx][ny] == 1) continue;
        // 已访问检查
        if (visited[nx][ny]) continue;

        dfs(nx, ny);

        // 如果已找到路径，立即返回（不继续探索其他分支）
        if (found) return;
    }

    // 四个方向都走不通 → 回溯，从路径中移除当前点
    path.pop_back();
    // visited 不用重置（已经走过的路不会再走，避免死循环）
}

int main() {
    cin >> n;
    cin >> sx >> sy >> ex >> ey;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> maze[i][j];
        }
    }

    // 起点或终点是障碍 → 不可达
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

    dfs(sx, sy);

    if (!found) {
        cout << -1 << endl;
    } else {
        cout << path.size() - 1 << endl;   // 步数 = 路径点数 - 1
        for (auto& p : path) {
            cout << p.first << " " << p.second << endl;
        }
    }

    return 0;
}