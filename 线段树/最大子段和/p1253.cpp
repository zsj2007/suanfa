#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 1000005;
const ll INF = 4e18;

ll a[N];

struct Node
{
    int l, r;

    ll mx;

    ll cover; // 覆盖标记
    ll add;   // 加法标记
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


// 覆盖
void cover_tag(int u, ll x)
{
    tree[u].mx = x;

    tree[u].cover = x;

    // 覆盖之后，之前的加法全部失效
    tree[u].add = 0;
}


// 加法
void add_tag(int u, ll x)
{
    tree[u].mx += x;

    // 只增加add
    tree[u].add += x;
}


// 下传
void pushdown(int u)
{
    // 先传覆盖
    if (tree[u].cover != INF)
    {
        cover_tag(u << 1, tree[u].cover);
        cover_tag(u << 1 | 1, tree[u].cover);

        tree[u].cover = INF;
    }


    // 再传加法
    if (tree[u].add != 0)
    {
        add_tag(u << 1, tree[u].add);
        add_tag(u << 1 | 1, tree[u].add);

        tree[u].add = 0;
    }
}


// 上传
void pushup(int u)
{
    tree[u].mx = max(
        tree[u << 1].mx,
        tree[u << 1 | 1].mx
    );
}


void build(int l, int r, int u)
{
    tree[u].l = l;
    tree[u].r = r;

    tree[u].cover = INF;
    tree[u].add = 0;


    if(l == r)
    {
        tree[u].mx = a[l];
        return;
    }


    int mid = (l + r) >> 1;


    build(l, mid, u << 1);
    build(mid + 1, r, u << 1 | 1);


    pushup(u);
}



// 区间修改
void update(int u, int L, int R, int op, ll x)
{
    if(inrange(L, R, u))
    {
        if(op == 1)
            cover_tag(u, x);

        else
            add_tag(u, x);

        return;
    }


    if(outrange(L, R, u))
        return;


    pushdown(u);


    update(u << 1, L, R, op, x);

    update(u << 1 | 1, L, R, op, x);


    pushup(u);
}



// 区间最大值
ll query(int u, int L, int R)
{
    if(inrange(L, R, u))
    {
        return tree[u].mx;
    }


    if(outrange(L, R, u))
        return -INF;


    pushdown(u);


    return max(
        query(u << 1, L, R),
        query(u << 1 | 1, L, R)
    );
}



int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);


    int n, q;

    cin >> n >> q;


    for(int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }


    build(1, n, 1);


    while(q--)
    {
        int op;

        cin >> op;


        if(op == 1)
        {
            int l, r;
            ll x;

            cin >> l >> r >> x;


            // 区间覆盖
            update(1, l, r, 1, x);
        }


        else if(op == 2)
        {
            int l, r;
            ll x;

            cin >> l >> r >> x;


            // 区间加
            update(1, l, r, 2, x);
        }


        else
        {
            int l, r;

            cin >> l >> r;


            cout << query(1, l, r) << '\n';
        }
    }


    return 0;
}