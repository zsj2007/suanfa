#include <bits/stdc++.h>
using namespace std;
const int N = 1005;
int n,m;
int sx, sy, ex, ey;            
int maze[N][N];                
int dist[N][N];                
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
int bfs() {
    
    memset(dist, -1, sizeof(dist));
    queue<pair<int, int>> q;
    q.push({sx, sy});
    dist[sx][sy] = 0;         
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        if (x == ex && y == ey) {
            return dist[x][y];
        }
        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];
            if (nx < 1 || nx > n || ny < 1 || ny > m) continue;
            if (maze[nx][ny] == 1) continue;
            if (dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    return -1;
}

int main() {
    cin >>n>>m;
  
    sx=1;
    sy=1;
    ex=n;
    ey=m;
    
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            char c;
            cin>>c;
            int a=c-'0';
            maze[i][j]=a;
        }
    }
    cout << bfs() << endl;
    return 0;
}