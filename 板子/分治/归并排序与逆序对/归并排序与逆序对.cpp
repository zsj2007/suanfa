const int N = 200005;
int a[N], tmp[N];
long long ans = 0;

void mergeSort(int l, int r) {
    if (l >= r) return;

    int mid = (l + r) / 2;

    mergeSort(l, mid);
    mergeSort(mid + 1, r);

    int i = l, j = mid + 1, k = l;

    while (i <= mid && j <= r) {
        if (a[i] <= a[j]) {
            tmp[k++] = a[i++];
        } else {
            ans += mid - i + 1;  // 核心！
            tmp[k++] = a[j++];
        }
    }//加左或加右

    while (i <= mid)
        tmp[k++] = a[i++];

    while (j <= r)
        tmp[k++] = a[j++];//i或j没加完，全补上

    for (int p = l; p <= r; p++)
        a[p] = tmp[p];
}