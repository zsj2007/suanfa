#include <bits/stdc++.h>
using namespace std;

const int N = 105;
const int INF = 1e9;

int n, q;
vector<pair<int, int>> g[N];  // g[u]存所有邻居，pair<节点编号, 边权>
int dp[N][N];   // dp[u][j]: u的子树保留j条边的最大苹果数
int sz[N];      // sz[u]: u的子树中当前已处理的边数
//没有说前面的一定是父节点，所以双向保存
void dfs(int u, int fa) {
    // 初始化：不保留任何边，苹果数为0
    dp[u][0] = 0;
    sz[u] = 0;
    
    // 遍历u的所有邻居
    for (int i = 0; i < g[u].size(); i++) {
        int v = g[u][i].first;   // 邻居的编号
        int w = g[u][i].second;  // u到v这条边的权值
        
        // 如果邻居是父节点，跳过（不走回头路）
        if (v == fa) {
            continue;
        }
        
        // 走到这里，说明v是u的儿子
        // ① 先递归处理儿子v
        dfs(v, u);
        
        // ② 儿子v处理完了，现在把v合并进u
        // 倒序枚举j，保证每个孩子只选一次（01背包）
        for (int j = sz[u] + sz[v] + 1; j >= 1; j--) {
            for (int k = 0; k <= sz[v]; k++) {
                // 如果u之前已经选了j-k-1条边，并且这个状态是可达的
                if (j - k - 1 >= 0 && dp[u][j - k - 1] != -INF) {
                    dp[u][j] = max(dp[u][j], 
                                   dp[u][j - k - 1] + dp[v][k] + w);
                }
            }
        }
        
        // 更新u的子树大小
        sz[u] = sz[u] + sz[v] + 1;  // +1就是u-v这条边
    }
}

int main() {
    cin >> n >> q;
    
    // 读入n-1条边
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        
        // 双向存边（因为不知道谁是父节点）
        g[u].push_back(make_pair(v, w));
        g[v].push_back(make_pair(u, w));
    }
    
    // 初始化dp为负无穷（表示不可达）
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= n; j++) {
            dp[i][j] = -INF;
        }
    }
    
    // 从根节点1开始DFS
    dfs(1, 0);
    
    // 输出答案
    cout << dp[1][q] << endl;
    
    return 0;
}