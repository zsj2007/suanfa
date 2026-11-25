#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int tr[N][26];
int fail[N];
int cnt[N];
int sum[N];

int tot = 0;

// 插入模式串
void insert(string s)
{
    int u = 0;

    for(int i = 0; i < (int)s.size(); i++)
    {
        int c = s[i] - 'a';

        if(tr[u][c] == 0)
        {
            tr[u][c] = ++tot;
        }

        u = tr[u][c];
    }

    cnt[u]++;
}

// 构建 AC 自动机
void build()
{
    queue<int> q;

    // 初始化根节点的直接子节点
    for(int c = 0; c < 26; c++)
    {
        int v = tr[0][c];

        if(v != 0)
        {
            fail[v] = 0;
            q.push(v);
        }
    }

    while(!q.empty())
    {
        int u = q.front();
        q.pop();

        // 当前节点及其 fail 链上有多少模式串结束
        sum[u] = cnt[u] + sum[fail[u]];

        for(int c = 0; c < 26; c++)
        {
            int v = tr[u][c];

            if(v != 0)
            {
                // 计算子节点的失配指针
                fail[v] = tr[fail[u]][c];
                q.push(v);
            }
            else
            {
                // 补全不存在的转移
                tr[u][c] = tr[fail[u]][c];
            }
        }
    }
}

// 查询文本串
long long query(string s)
{
    int u = 0;
    long long ans = 0;

    for(int i = 0; i < (int)s.size(); i++)
    {
        int c = s[i] - 'a';

        u = tr[u][c];

        ans += sum[u];
    }

    return ans;
}

int main()
{
    int n;
    cin >> n;

    for(int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;

        insert(s);
    }

    build();

    string text;
    cin >> text;

    cout << query(text) << '\n';

    return 0;
}