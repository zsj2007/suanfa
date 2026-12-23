#include <bits/stdc++.h>

using namespace std;


using ll = long long;
const ll oo = 1e18;
const int N = 505;


// d[u][v] 表示点 u 到点 v 的距离。
ll d[N][N];

int q;
int main() {
    ios::sync_with_stdio(0);
    cin.tie(nullptr);

    // 点数 n，边数 m。
    int n, m;

    cin >> n >> m>>q;

    // 初始化。
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++)
            d[i][j] = oo;
        d[i][i] = 0;
    }

    for (int i = 1; i <= m; i++) {
        int u, v; ll w;
        cin >> u >> v >> w;
        d[u][v] = min(d[u][v], w);
         d[v][u] = min(d[v][u], w);
    }

    // 三重循环即是 Floyd 算法。
    // 如果你忘了三重循环的顺序，有研究指出只要把三重循环
    // 重复执行三次，得到的结果一定是正确的。
    // 如有兴趣可以参见：https://arxiv.org/abs/1904.01210
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

                for(int i=0;i<q;i++)
                {
                    int a,b;
                    cin>>a>>b;
                    if(d[a][b]!=oo)
                    cout<<d[a][b]<<endl;
                    else
                    {
                        cout<<-1<<endl;
                    }
                }
                return 0;
    }