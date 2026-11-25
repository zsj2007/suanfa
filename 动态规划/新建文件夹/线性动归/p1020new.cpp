#include <bits/stdc++.h>
using namespace std;

int main()
{
    vector<int> a;
    int x;

    while(cin >> x)
        a.push_back(x);


    // 第一问：最长不上升子序列 >=
    vector<int> d1;

    for(int x : a)
    {
        // 找第一个 < x 的位置
        // 等价写法：维护下降序列
        auto it = upper_bound(d1.begin(), d1.end(), x, greater<int>());

        if(it == d1.end())
            d1.push_back(x);
        else
            *it = x;
    }


    // 第二问：最长上升子序列 <
    vector<int> d2;

    for(int x : a)
    {
        // 找第一个 >= x 的位置
        auto it = lower_bound(d2.begin(), d2.end(), x);

        if(it == d2.end())
            d2.push_back(x);
        else
            *it = x;
    }


    cout << d1.size() << endl;
    cout << d2.size() << endl;


    return 0;
}