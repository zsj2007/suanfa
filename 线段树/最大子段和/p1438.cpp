#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 100005;

ll a[N];

struct Node
{
    int l, r;

    ll fir; // 当前区间左端点的增加量
    ll del; // 公差
};

Node tree[N * 4];


bool inrange(int l, int r, int u)
{
    return (l <= tree[u].l && tree[u].r <= r);
}


bool outrange(int l, int r, int u)
{
    return (l > tree[u].r || r < tree[u].l);
}


// 给节点打等差标记
void maketag(int u, ll fir, ll del)
{
    tree[u].fir += fir;
    tree[u].del += del;
}


// 建树
void build(int l, int r, int u)
{
    tree[u].l = l;
    tree[u].r = r;

    tree[u].fir = 0;
    tree[u].del = 0;

    if (l == r)
        return;

    int mid = (l + r) >> 1;

    build(l, mid, u << 1);
    build(mid + 1, r, u << 1 | 1);
}


// 区间加等差数列
// [L,R] 加 x,x+d,x+2d...
void update(int u, int L, int R, ll x, ll d)
{
    if (inrange(L, R, u))
    {
        // 当前节点左端点对应的增加量
        ll add = x + (tree[u].l - L) * d;

        maketag(u, add, d);

        return;
    }


    if (outrange(L, R, u))
        return;


    update(u << 1, L, R, x, d);
    update(u << 1 | 1, L, R, x, d);
}



// 查询第 p 个数
/*ll query(int u, int p)
{
    ll ans = a[p];


    // 当前节点的等差标记对 p 的贡献
    ans += tree[u].fir
        + (p - tree[u].l) * tree[u].del;


    if (tree[u].l == tree[u].r)
        return ans;


    int mid = (tree[u].l + tree[u].r) >> 1;


    if (p <= mid)
        return query(u << 1, p);
    else
        return query(u << 1 | 1, p);
}

*/
ll query(int u, int p)
{
    ll ans = tree[u].fir
        + (p - tree[u].l) * tree[u].del;


    if (tree[u].l == tree[u].r)
        return a[p] + ans;


    int mid = (tree[u].l + tree[u].r) >> 1;


    if (p <= mid)
        return ans + query(u << 1, p);
    else
        return ans + query(u << 1 | 1, p);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int n, m;

    cin >> n >> m;


    for (int i = 1; i <= n; i++)
        cin >> a[i];


    build(1, n, 1);


    while (m--)
    {
        int op;

        cin >> op;


        if (op == 1)
        {
            int L, R;
            ll K, D;

            cin >> L >> R >> K >> D;


            // [L,R] 加 K,K+D,...
            update(1, L, R, K, D);
        }
        else
        {
            int p;

            cin >> p;

            cout << query(1, p) << '\n';
        }
    }


    return 0;
}