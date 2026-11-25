#include <bits/stdc++.h>
using namespace std;

vector<int> z_function(string s)
{
    int n = s.size();

    vector<int> z(n, 0);

    int l = 0, r = 0;

    for(int i = 1; i < n; i++)
    {
        // 当前下标在已经匹配的 Z 区间中
        if(i < r)
        {
            z[i] = min(r - i, z[i - l]);
        }

        // 继续向右匹配
        while(i + z[i] < n &&
              s[z[i]] == s[i + z[i]])
        {
            z[i]++;
        }

        // 更新最右匹配区间
        if(i + z[i] > r)
        {
            l = i;
            r = i + z[i];
        }
    }

    if(n > 0)
        z[0] = n;

    return z;
}

int main()
{
    string s;
    cin >> s;

    vector<int> z = z_function(s);

    for(int i = 0; i < (int)z.size(); i++)
    {
        cout << z[i] << " ";
    }

    return 0;
}