#include <iostream>
#include <algorithm>

using namespace std;

const int MAX_VERTEX = 5005;
const int MAX_EDGE = 200005;

struct Edge {
    int from;
    int to;
    int weight;
};

Edge edges[MAX_EDGE];

// 并查集的父节点数组
int parent[MAX_VERTEX];

// 查找所在集合的根节点，并进行路径压缩
int findRoot(int vertex) {
    if (parent[vertex] != vertex) {
        parent[vertex] = findRoot(parent[vertex]);
    }

    return parent[vertex];
}

// 按照边权从小到大排序
bool compareEdge(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

int main() {
    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= m; i++) {
        cin >> edges[i].from
            >> edges[i].to
            >> edges[i].weight;
    }

    // 初始化并查集：每个点最开始各自属于一个集合
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    // 将所有边按照权值从小到大排列
    sort(edges + 1, edges + m + 1, compareEdge);

    long long answer = 0;
    int selectedEdgeCount = 0;

    // 从权值最小的边开始检查
    for (int i = 1; i <= m; i++) {
        int fromRoot = findRoot(edges[i].from);
        int toRoot = findRoot(edges[i].to);

        // 两个点已经连通，加入这条边会形成环
        if (fromRoot == toRoot) {
            continue;
        }

        // 合并两个连通块
        parent[fromRoot] = toRoot;

        answer += edges[i].weight;
        selectedEdgeCount++;

        // 一棵包含 n 个点的树恰好有 n-1 条边
        if (selectedEdgeCount == n - 1) {
            break;
        }
    }

    if (selectedEdgeCount == n - 1) {
        cout << answer << '\n';
    } else {
        cout << "orz\n";
    }

    return 0;
}