#include <stdio.h>
#include <stdlib.h>

#define MAXN 500010
#define ls (p << 1)
#define rs (p << 1 | 1)
#define max(a, b) ((a) > (b) ? (a) : (b))

struct Node {
    int l, r;
    int sum, lsum, rsum, ans;
} t[MAXN * 4];

int a[MAXN];

// swap 函数（指针传参）
void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// pushup：合并左右儿子信息
void pushup(int p) {
    t[p].sum = t[ls].sum + t[rs].sum;
    t[p].lsum = max(t[ls].lsum, t[ls].sum + t[rs].lsum);
    t[p].rsum = max(t[rs].rsum, t[rs].sum + t[ls].rsum);
    t[p].ans = max(max(t[ls].ans, t[rs].ans), t[ls].rsum + t[rs].lsum);
}

// build：建树
void build(int p, int l, int r) {
    t[p].l = l;
    t[p].r = r;
    if (l == r) {
        t[p].sum = a[l];
        t[p].lsum = a[l];
        t[p].rsum = a[l];
        t[p].ans = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(ls, l, mid);
    build(rs, mid + 1, r);
    pushup(p);
}

// update：单点修改
void update(int p, int x, int v) {
    if (t[p].l == t[p].r) {
        t[p].sum = v;
        t[p].lsum = v;
        t[p].rsum = v;
        t[p].ans = v;
        return;
    }
    int mid = (t[p].l + t[p].r) >> 1;
    if (x <= mid)
        update(ls, x, v);
    else
        update(rs, x, v);
    pushup(p);
}

// query：区间查询（返回结构体）
struct Node query(int p, int l, int r) {
    if (t[p].l >= l && t[p].r <= r) {
        return t[p];
    }
    
    int mid = (t[p].l + t[p].r) >> 1;
    
    if (r <= mid)
        return query(ls, l, r);
    if (l > mid)
        return query(rs, l, r);
    
    struct Node left = query(ls, l, mid);
    struct Node right = query(rs, mid + 1, r);
    
    struct Node res;
    res.sum = left.sum + right.sum;
    res.lsum = max(left.lsum, left.sum + right.lsum);
    res.rsum = max(right.rsum, right.sum + left.rsum);
    res.ans = max(max(left.ans, right.ans), left.rsum + right.lsum);
    
    return res;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    
    int i;
    for (i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    
    build(1, 1, n);
    
    while (m--) {
        int op, x, y;
        scanf("%d %d %d", &op, &x, &y);
        if (op == 1) {
            if (x > y) swap(&x, &y);  // 注意：传地址
            printf("%d\n", query(1, x, y).ans);
        } else {
            update(1, x, y);
        }
    }
    
    return 0;
}

