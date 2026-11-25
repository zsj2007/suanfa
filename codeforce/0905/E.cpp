#include <bits/stdc++.h>
using namespace std;

#define M 200005

vector<vector<int>> vis;

struct Edge
{
    int to;
    int nxt;
};

Edge edge[M];
int h[M];
int cnt;

int n, m;

void add(int a, int b);
void build(int a, int fa);

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 0; i < n - 1; i++)
    {
        int a, b;
        cin >> a >> b;

        add(a, b);
        add(b, a);
    }

    vis.assign(n + 1, vector<int>(n + 1, 0));

    build(1, 0);

    for (int q = 0; q < m; q++)
    {
        int k;
        cin >> k;

        vector<int> tmp(k);

        for (int i = 0; i < k; i++)
        {
            cin >> tmp[i];
        }

        int flag = 0;

        for (int i = 1; i <= n; i++)
        {
            bool ok = true;

            
            for (int j = 0; j < k; j++)
            {
                if (vis[i][tmp[j]] == 0)
                {
                    ok = false;
                    break;
                }
            }

            if (ok)
            {
                flag = 1;
                break;
            }
        }

        if (flag)
            cout << "YES\n";
        else
            cout << "NO\n";
    }

    return 0;
}

void add(int a, int b)
{
    edge[++cnt].to = b;
    edge[cnt].nxt = h[a];
    h[a] = cnt;
}

void build(int a, int fa)
{
    // 继承父亲那条路径已经覆盖的所有节点
    if (fa != 0)
   vis[a] = vis[fa];
    vis[a][a] = 1;

    for (int i = h[a]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;

        if (v == fa)
            continue;

        vis[a][v] = 1;
    }

   
    for (int i = h[a]; i; i = edge[i].nxt)
    {
        int v = edge[i].to;

        if (v == fa)
            continue;

        build(v, a);
    }
}