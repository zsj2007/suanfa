#include<bits/stdc++.h>
using namespace std;

#define M 1000005
#define INF 0x3f3f3f3f

int to[M], h[M], nxt[M], cnt;
int to1[M], h1[M], nxt1[M], cnt1;
int num[M];

struct node
{
    int min1;
    int max1;
    int ans;
};

node dp[M];

void add(int in, int out, int val)
{
    // 原图 in -> out
    to[++cnt] = out;
    nxt[cnt] = h[in];
    h[in] = cnt;

    // 反图 out -> in
    to1[++cnt1] = in;
    nxt1[cnt1] = h1[out];
    h1[out] = cnt1;

    if(val == 2)
    {
        // 原图 out -> in
        to[++cnt] = in;
        nxt[cnt] = h[out];
        h[out] = cnt;

        // 反图 in -> out
        to1[++cnt1] = out;
        nxt1[cnt1] = h1[in];
        h1[in] = cnt1;
    }
}

// 从 1 沿原图传播 min
void my_min(int pos)
{
    for(int i = h[pos]; i; i = nxt[i])
    {
        int v = to[i];

        // 如果从 pos 到 v，
        // 那么这条路线到 v 为止的最低价格
        int new_min = min(dp[pos].min1, num[v]);

        // 只有产生了更好的信息，才继续传播
        if(new_min < dp[v].min1)
        {
            dp[v].min1 = new_min;
            my_min(v);
        }
    }
}

// 从 n 沿反图传播 max
void my_max(int pos)
{
    for(int i = h1[pos]; i; i = nxt1[i])
    {
        int v = to1[i];

        // 反图 pos -> v
        // 对应原图 v -> pos
        int new_max = max(dp[pos].max1, num[v]);

        // 只有 max 真的提高，才继续传播
        if(new_max > dp[v].max1)
        {
            dp[v].max1 = new_max;
            my_max(v);
        }
    }
}

int main()
{
    int n, m;
    scanf("%d%d", &n, &m);

    for(int i = 1; i <= n; i++)
    {
        scanf("%d", &num[i]);

        dp[i].min1 = INF;
        dp[i].max1 = -INF;
    }

    for(int i = 0; i < m; i++)
    {
        int a, b, op;
        scanf("%d%d%d", &a, &b, &op);

        add(a, b, op);
    }

    dp[1].min1 = num[1];
    dp[n].max1 = num[n];

    // 谁先谁后无所谓
    my_max(n);
    my_min(1);

    int anss = 0;

    for(int i = 1; i <= n; i++)
    {
        // 必须满足 1 -> i -> n
        if(dp[i].min1 == INF || dp[i].max1 == -INF)
            continue;

        dp[i].ans = dp[i].max1 - dp[i].min1;
        anss = max(anss, dp[i].ans);
    }

    printf("%d", anss);

    return 0;
}



/*
void my_min()
{
    queue<int> q;

    q.push(1);
    inq[1] = 1;

    while(!q.empty())
    {
        int pos = q.front();
        q.pop();

        inq[pos] = 0;

        for(int i = h[pos]; i; i = nxt[i])
        {
            int v = to[i];

            int new_min = min(dp[pos].min1, num[v]);

            if(new_min < dp[v].min1)
            {
                dp[v].min1 = new_min;

                if(!inq[v])
                {
                    q.push(v);
                    inq[v] = 1;
                }
            }
        }
    }
}*/
//用消息队列代替递归函数，防止递归爆栈