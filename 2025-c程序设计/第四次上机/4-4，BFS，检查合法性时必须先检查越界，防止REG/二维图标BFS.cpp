


#include <stdio.h>
#include <string.h>

#define MAXN 1005

// 四个方向：上下左右
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

// 迷宫、访问标记、步数记录
int maze[MAXN][MAXN];
int vis[MAXN][MAXN];
int step[MAXN][MAXN];
int n;

// 队列结构（手写，和你树那题完全一样）
typedef struct {
    int x, y;
} Node;

Node q[MAXN * MAXN];
int front, rear;

// 初始化队列
void InitQueue() {
    front = rear = 0;
}

// 入队
void EnQueue(int x, int y) {
    q[rear].x = x;
    q[rear].y = y;
    rear++;
}

// 出队
Node DeQueue() {
    return q[front++];
}

// 判断队列空
int IsEmpty() {
    return front == rear;
}

// ======================
// BFS 核心函数（框架给你，核心你来写）
// ======================
int BFS(int startX, int startY, int endX, int endY) {
    // 初始化
    InitQueue();
    memset(vis, 0, sizeof(vis));
    memset(step, 0, sizeof(step));

    // 起点入队
    EnQueue(startX, startY);
    vis[startX][startY] = 1;

    while (!IsEmpty()) {
        // 取出队头
        Node now = DeQueue();
        int x = now.x;
        int y = now.y;

        // 如果到终点，直接返回步数
        if (x == endX && y == endY) {
            return step[x][y];
        }
		int i;
		for(i=0;i<4;i++)
		{
			int nx=x+dx[i];
			int ny=y+dy[i];
			if(nx>=1&&nx<=n&&ny>=1&&ny<=n&&maze[nx][ny]==0&&vis[nx][ny]==0)
			{
				EnQueue(nx,ny);
				vis[nx][ny]=1;
				step[nx][ny]=step[x][y]+1;
			}
		 } 
        // ==============================================
        // 【核心部分：留给你写】
        // 遍历 4 个方向
        // 1. 计算新坐标 nx = x + dx[i], ny = y + dy[i]
        // 2. 判断：不越界 + 不是墙 + 没走过
        // 3. 标记访问 vis[nx][ny] = 1
        // 4. 记录步数 step[nx][ny] = step[x][y] + 1
        // 5. 入队 EnQueue(nx, ny)
        // ==============================================



    }

    // 队空还没找到，返回 -1
    return -1;
}

int main() {
    int r1, c1, r2, c2;
    scanf("%d", &n);
    scanf("%d %d %d %d", &r1, &c1, &r2, &c2);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            scanf("%d", &maze[i][j]);
        }
    }

    int ans = BFS(r1, c1, r2, c2);
    printf("%d", ans);
    return 0;
}
