#include<bits/stdc++.h>
using namespace std;

using ll = long long;

int n;
vector<ll> a;
ll ans = 0;

// 1基数组，排序区间[1,n]
// ans：已有元素向右移动一格的总次数
void insertion_sort(int n)
{
    for(int i = 2; i <= n; i++)
    {
        ll key = a[i];  // 保存待插入元素
        int j = i - 1;

        // 将严格大于key的元素右移
        while(j >= 1 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
            ans++;
        }

        // 将key插入空位
        a[j + 1] = key;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    a.resize(n + 1);

    for(int i = 1; i <= n; i++)
        cin >> a[i];

    insertion_sort(n);

    for(int i = 1; i <= n; i++)
        cout << a[i] << " ";

    cout << '\n' << ans << '\n';

    return 0;
}