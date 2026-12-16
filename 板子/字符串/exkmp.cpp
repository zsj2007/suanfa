
    
  
#include<bits/stdc++.h>
using namespace std;

// 1. Z 函数：z[i] = LCP(s, s[i...n-1])
// 0 基下标，闭区间 [l,r]，z[0] = n
// 时间 O(n)，空间 O(n)
vector<int> z_function(const string& s)
{
    int n = s.size();
    vector<int> z(n, 0);
    if(n == 0)
        return z;

    z[0] = n;
    int l = 0, r = -1;

    for(int i = 1; i < n; i++)
    {
        if(i <= r)
            z[i] = min(z[i-l], r-i+1);

        while(i+z[i] < n && s[i+z[i]] == s[z[i]])
            z[i]++;

        if(z[i] > 0 && i+z[i]-1 > r)
        {
            l = i;
            r = i+z[i]-1;
        }
    }
    return z;
}

// 2. 扩展 KMP：ext[i] = LCP(b, a[i...n-1])
// a 为文本串，b 为模式串；时间 O(n+m)，空间 O(n+m)
vector<int> exkmp(const string& a, const string& b)
{
    int n = a.size(), m = b.size();
    vector<int> ext(n, 0);
    if(m == 0)
        return ext;

    vector<int> z = z_function(b);
    int l = 0, r = -1;

    for(int i = 0; i < n; i++)
    {
        if(i <= r)
            ext[i] = min(z[i-l], r-i+1);

        while(i+ext[i] < n && ext[i] < m &&
              a[i+ext[i]] == b[ext[i]])
            ext[i]++;

        if(ext[i] > 0 && i+ext[i]-1 > r)
        {
            l = i;
            r = i+ext[i]-1;
        }
    }
    return ext;
}

// 3. 所有非空公共真前后缀长度（从长到短），O(n)
vector<int> borders_z(const string& s)
{
    int n = s.size();
    vector<int> z = z_function(s), res;
    for(int i = 1; i < n; i++)
    {
        if(i+z[i] == n)
            res.push_back(z[i]);
    }
    return res;
}

// 4. 最短周期长度（允许最后一个周期不完整），O(n)
int min_period_z(const string& s)
{
    int n = s.size();
    vector<int> z = z_function(s);
    for(int i = 1; i < n; i++)
    {
        if(i+z[i] == n)
            return i;
    }
    return n;
}

// 5. 最小完整循环节；不能由更短的串重复构成时返回 -1，O(n)
int min_repeat_z(const string& s)
{
    int n = s.size();
    if(n == 0)
        return 0;
    int p = min_period_z(s);
    return (p < n && n % p == 0) ? p : -1;
}

// 6. 所有完整匹配位置（0 基，允许重叠），O(n+m)
// 空模式串约定返回空结果
vector<int> match_z(const string& a, const string& b)
{
    vector<int> res;
    if(b.empty())
        return res;
    vector<int> ext = exkmp(a, b);
    int m = b.size();
    for(int i = 0; i < (int)ext.size(); i++)
    {
        if(ext[i] == m)
            res.push_back(i);
    }
    return res;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    if(!(cin >> a >> b))
        return 0;

    // 示例：第一行输出模式串 b 的 Z 数组，第二行输出 ext 数组。
    // 输入：ababcababa ababa
    // 输出：5 0 3 0 1

