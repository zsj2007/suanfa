#include<bits/stdc++.h>
using namespace std;

// 1. 求前缀函数 pi 数组
vector<int> prefix(const string& s)
{
    int n = s.size();
    vector<int> pi(n, 0);

    for(int i = 1; i < n; i++)
    {
        int j = pi[i-1];

        while(j > 0 && s[i] != s[j])
        {
            j = pi[j-1];
        }

        if(s[i] == s[j])
        {
            j++;
        }

        pi[i] = j;
    }

    return pi;
}

// 2. KMP 字符串匹配
// 返回所有匹配位置（0基，允许重叠）
vector<int> kmp(const string& a, const string& b)
{
    vector<int> res;

    if(b.empty())
        return res;

    vector<int> pi = prefix(b);

    int n = a.size();
    int m = b.size();
    int j = 0;

    for(int i = 0; i < n; i++)
    {
        while(j > 0 && a[i] != b[j])
        {
            j = pi[j-1];
        }

        if(a[i] == b[j])
        {
            j++;
        }

        if(j == m)
        {
            res.push_back(i-j+1);
            j = pi[j-1];
        }
    }

    return res;
}

// 3. 求所有非空公共真前后缀长度（从长到短）
vector<int> borders(const string& s)
{
    vector<int> res;

    if(s.empty())
        return res;

    vector<int> pi = prefix(s);

    int k = pi.back();

    while(k > 0)
    {
        res.push_back(k);
        k = pi[k-1];
    }

    return res;
}

// 4. 求最短周期长度（允许最后一个周期不完整）
int min_period(const string& s)
{
    if(s.empty())
        return 0;

    vector<int> pi = prefix(s);

    return s.size() - pi.back();
}

// 5. 求最小完整循环节
// 无法由更短的字符串完整重复构成时，返回 -1
int min_repeat(const string& s)
{
    int n = s.size();

    if(n == 0)
        return 0;

    int p = min_period(s);

    if(p < n && n % p == 0)
    {
        return p;
    }

    return -1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s1, s2;
    cin >> s1 >> s2;

    vector<int> ans = kmp(s1, s2);

    for(int x : ans)
    {
        cout << x << '\n';
    }

    return 0;
}