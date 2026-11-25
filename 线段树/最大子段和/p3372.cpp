#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 100005;

ll a[N];

struct Node
{
    int l, r;

    ll sum;
    ll lazy;
};

Node tree[N * 4];


void pushup(int u)
{
    tree[u].sum =
        tree[u << 1].sum
        +
        tree[u << 1 | 1].sum;
}


void maketag(int u, ll x)
{
    int len = tree[u].r - tree[u].l + 1;

    tree[u].lazy += x;
    tree[u].sum += len * x;
}


void pushdown(int u)
{
    if (tree[u].lazy == 0)
        return;

    ll x = tree[u].lazy;

    maketag(u << 1, x);
    maketag(u << 1 | 1, x);

    tree[u].lazy = 0;
}


void build(int u, int l, int r)
{
    tree[u].l = l;
    tree[u].r = r;

    tree[u].lazy = 0;

    if (l == r)
    {
        tree[u].sum = a[l];
        return;
    }

    int mid = (l + r) >> 1;

    build(u << 1, l, mid);
    build(u << 1 | 1, mid + 1, r);

    pushup(u);
}


void update(int u, int L, int R, ll x)
{
    // 完全包含
    if (L <= tree[u].l && tree[u].r <= R)
    {
        maketag(u, x);
        return;
    }

    pushdown(u);

    int mid = (tree[u].l + tree[u].r) >> 1;

    if (L <= mid)
        update(u << 1, L, R, x);

    if (R > mid)
        update(u << 1 | 1, L, R, x);

    pushup(u);
}


ll query(int u, int L, int R)
{
    // 完全包含
    if (L <= tree[u].l && tree[u].r <= R)
    {
        return tree[u].sum;
    }

    pushdown(u);

    int mid = (tree[u].l + tree[u].r) >> 1;

    ll ans = 0;

    if (L <= mid)
        ans += query(u << 1, L, R);

    if (R > mid)
        ans += query(u << 1 | 1, L, R);

    return ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    // 读入原数组
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }

    // 建线段树
    build(1, 1, n);

    // m 次操作
    while (m--)
    {
        int op;
        cin >> op;

        if (op == 1)
        {
            int L, R;
            long long x;

            cin >> L >> R >> x;

            // 区间 [L,R] 每个数都 +x
            update(1, L, R, x);
        }
        else if (op == 2)
        {
            int L, R;
            cin >> L >> R;

            // 查询区间 [L,R] 的和
            cout << query(1, L, R) << '\n';
        }
    }

    return 0;
}