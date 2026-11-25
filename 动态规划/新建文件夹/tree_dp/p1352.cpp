#include <iostream>
#include <vector>
using namespace std;

const int N = 6005;
int n;
int happy[N];
vector<int> son[N];   // son[u] 存所有子节点
bool has_father[N];
int dp[N][2];

void dfs(int u) {
    dp[u][0] = 0;
    dp[u][1] = happy[u];
    
    // 遍历所有子节点（这里就是 vector 的用法）
    for (int i = 0; i < son[u].size(); i++) {
        int v = son[u][i];
        dfs(v);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        dp[u][1] += dp[v][0];
    }
}

int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) 
        cin >> happy[i];
    
    for (int i = 1; i < n; i++) {
        int l, k;
        cin >> l >> k;
        son[k].push_back(l);   // 把 l 加到 k 的子节点列表里
        has_father[l] = true;
    }
    
    int root = 1;
    while (has_father[root]) root++;//find root
    
    dfs(root);//从根节点开始dfs,利用递归的回溯，本身就能便捷的找到父子关系。父节点回溯时，会自动合并所有子节点
    cout << max(dp[root][0], dp[root][1]) << endl;
    
    return 0;
}