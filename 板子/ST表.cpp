const int N = 100005;
int st[N][20], lg[N];
int a[N];

// O(n log n)
void init(int n) {
    for (int i = 2; i <= n; i++)
        lg[i] = lg[i >> 1] + 1;

    for (int i = 1; i <= n; i++)
        st[i][0] = a[i];

    for (int j = 1; j <= lg[n]; j++) {
        for (int i = 1; i + (1 << j) - 1 <= n; i++) {
            st[i][j] = max(st[i][j - 1],
                           st[i + (1 << (j - 1))][j - 1]);
        }
    }
}

// O(1)
int query(int l, int r) {
    int k = lg[r - l + 1];
    return max(st[l][k], st[r - (1 << k) + 1][k]);
}
//O(nlogn)建图，O(1)查找区间最大/最小/GCD/& 等允许子区间有重叠的性质