#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// 表示一条邻接边
struct Edge {
    int to;       // 边的终点
    int weight;   // 边权
};

// 表示优先队列中的一个候选点
struct Node {
    int vertex;      // 点的编号
    int minWeight;   // 该点接入生成树的最小边权
};

// 定义小根堆的比较规则
struct CompareNode {
    bool operator()(const Node& a, const Node& b) const {
        return a.minWeight > b.minWeight;
    }
};

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<Edge>> graph(n + 1);

    for (int i = 1; i <= m; i++) {
        int u, v, weight;
        cin >> u >> v >> weight;

        Edge edge1;
        edge1.to = v;
        edge1.weight = weight;
        graph[u].push_back(edge1);

        Edge edge2;
        edge2.to = u;
        edge2.weight = weight;
        graph[v].push_back(edge2);
    }

    // minDistance[i] 表示点 i 接入当前生成树的最小边权
    vector<int> minDistance(n + 1, INT_MAX);

    // inTree[i] 表示点 i 是否已经加入最小生成树
    vector<bool> inTree(n + 1, false);

    priority_queue<Node, vector<Node>, CompareNode> minHeap;

    // 从点 1 开始
    minDistance[1] = 0;

    Node startNode;
    startNode.vertex = 1;
    startNode.minWeight = 0;
    minHeap.push(startNode);

    long long totalWeight = 0;
    int vertexCount = 0;

    while (!minHeap.empty() && vertexCount < n) {
        Node currentNode = minHeap.top();
        minHeap.pop();

        int currentVertex = currentNode.vertex;
        int currentWeight = currentNode.minWeight;

        // 这个点已经进入生成树，说明弹出的是旧记录
        if (inTree[currentVertex]) {
            continue;
        }

        // 将当前点加入生成树
        inTree[currentVertex] = true;
        vertexCount++;
        totalWeight += currentWeight;

        // 用当前点连接的边更新其他点
        for (int i = 0; i < graph[currentVertex].size(); i++) {
            Edge currentEdge = graph[currentVertex][i];

            int nextVertex = currentEdge.to;
            int edgeWeight = currentEdge.weight;

            if (!inTree[nextVertex] &&
                edgeWeight < minDistance[nextVertex]) {

                minDistance[nextVertex] = edgeWeight;

                Node nextNode;
                nextNode.vertex = nextVertex;
                nextNode.minWeight = edgeWeight;
                minHeap.push(nextNode);
            }
        }
    }

    if (vertexCount == n) {
        cout << totalWeight << '\n';
    } else {
        // P3366 要求图不连通时输出 orz
        cout << "orz\n";
    }

    return 0;
}



#include <iostream>
#include <climits>

using namespace std;

const int MAX_N = 105;

int graph[MAX_N][MAX_N];
int minDistance[MAX_N];
bool inTree[MAX_N];

int main() {
    int n;
    cin >> n;

    // 输入邻接矩阵
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> graph[i][j];
        }
    }

    // 初始化
    for (int i = 1; i <= n; i++) {
        minDistance[i] = INT_MAX;
        inTree[i] = false;
    }

    // 从点 1 开始建立最小生成树
    minDistance[1] = 0;

    int answer = 0;

    // 每轮选择一个点，一共选择 n 个点
    for (int round = 1; round <= n; round++) {
        int currentVertex = -1;

        // 找到未进入生成树且 minDistance 最小的点
        for (int vertex = 1; vertex <= n; vertex++) {
            if (!inTree[vertex]) {
                if (currentVertex == -1 ||
                    minDistance[vertex] < minDistance[currentVertex]) {
                    currentVertex = vertex;
                }
            }
        }

        // 将这个点加入最小生成树
        inTree[currentVertex] = true;
        answer += minDistance[currentVertex];

        // 用新加入的点更新其他点的 minDistance
        for (int nextVertex = 1; nextVertex <= n; nextVertex++) {
            if (!inTree[nextVertex] &&
                graph[currentVertex][nextVertex] < minDistance[nextVertex]) {

                minDistance[nextVertex] =
                    graph[currentVertex][nextVertex];
            }
        }
    }

    cout << answer << '\n';

    return 0;
}