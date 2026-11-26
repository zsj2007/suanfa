#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<int>> graph(n + 1);
    vector<int> in(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >>a>>b;
        graph[a].push_back(b);
        ++in[b];
    }
    queue<int> q;
    for (int u = 1; u <= n; ++u) {
        if (in[u]==0){
            q.push(u);
        }
    }

    int p= 0;
    while (!q.empty()) {
        int u =q.front();
        q.pop();
        ++p;
        for (int v : graph[u]) {
            if (--in[v]==0) {
                q.push(v);
            }
        }
    }
    if(p==n)
    {
        cout<<"Yes"<<endl;
    }
    else
    cout<<"No"<<endl;
    return 0;
}