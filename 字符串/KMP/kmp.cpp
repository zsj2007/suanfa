/*#include<bits/stdc++.h>
using namespace std;
#define M 1000005
string s1,s2;
int tui[M];
vector<int>ans;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>s1;
    cin>>s2;
    int len1=s1.length(),len2=s2.length();
    /*for(int i=2;i<len2;i++)
    {
        string tmp=s2.substr(0,i);
        reverse(tmp.begin(),tmp.end());
        for(int j=0;j<=i-1;j++)
        {
            tui[i]=i-1;
            if(s2[j]!=tmp[j])
            {
                tui[i]=j;
                break;
            }
        }

    }
   tui[0] = tui[1] = 0;                    // tui[j] = s2[0..j-1] 的最长 border
for (int i = 1; i < len2; ++i) {        // 正在算 tui[i+1]
    int k = tui[i];
    while (k > 0 && s2[i] != s2[k]) k = tui[k];
    if (s2[i] == s2[k]) ++k;
    tui[i + 1] = k;
}
    int z1=0;
    int z2=0;
    while(z1<=len1-len2)
    {   
        int flag=0;
        ans.push_back(z1);
        while(z2<len2)
        {
        
        if(s1[z1+z2]!=s2[z2])
        {
            ans.pop_back();
            z1+=z2-tui[z2];
            z2=tui[z2];
            flag=1;
            break;
            
        }
         ++z2;  

    
    }
    if(flag==0)
    z1++;



    }
    for(int i=0;i<ans.size();i++)
    {
        cout<<ans[i]<<endl;
    }
    return 0;
}*/
// ============================================================
//  KMP 模板 —— 全部 0-indexed，已验证
//  约定：pi[i] = s[0..i] 的最长「真前缀 == 真后缀」长度
// ============================================================
#include <bits/stdc++.h>
using namespace std;

/* ---------- 1. 前缀函数（next / π 表） O(|s|) ---------- */
vector<int> prefix_function(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];                     // 继承前一位的最长 border
        while (j > 0 && s[i] != s[j])          // 失配就沿 border 链退
            j = pi[j - 1];
        if (s[i] == s[j]) ++j;                 // 能接上就 +1
        pi[i] = j;
    }
    return pi;
}

/* ---------- 2. 匹配：返回所有出现起点（0-based） O(|t|+|p|) ---------- */
vector<int> kmp_search(const string& t, const string& p) {
    vector<int> res;
    if (p.empty() || t.size() < p.size()) return res;
    vector<int> pi = prefix_function(p);
    int m = (int)p.size(), j = 0;
    for (int i = 0; i < (int)t.size(); ++i) {
        while (j > 0 && t[i] != p[j]) j = pi[j - 1];
        if (t[i] == p[j]) ++j;
        if (j == m) {                          // 命中 [i-m+1, i]
            res.push_back(i - m + 1);
            j = pi[j - 1];                     // 别清零！继续找下一次
        }
    }
    return res;
}

/* ---------- 3. 常用延伸 ---------- */

// 所有 border 长度（从长到短）
vector<int> borders(const string& s) {
    vector<int> pi = prefix_function(s), res;
    for (int k = pi.empty() ? 0 : pi.back(); k > 0; k = pi[k - 1])
        res.push_back(k);
    return res;
}

// 最小循环节长度；返回 -1 表示整串不能由某个更短的串重复构成
int min_period(const string& s) {
    int n = (int)s.size();
    if (n == 0) return 0;
    vector<int> pi = prefix_function(s);
    int p = n - pi[n - 1];
    return (n % p == 0) ? p : -1;
}

/* ---------- 4. 洛谷 P3375【模板】KMP 完整解答 ---------- */
// 输出：每行一个 1-based 出现位置；最后一行 |s2| 个整数（π 数组）
void solve_P3375() {
    string s1, s2;
    cin >> s1 >> s2;
    vector<int> pi = prefix_function(s2);
    int m = (int)s2.size(), j = 0;
    for (int i = 0; i < (int)s1.size(); ++i) {
        while (j > 0 && s1[i] != s2[j]) j = pi[j - 1];
        if (s1[i] == s2[j]) ++j;
        if (j == m) { cout << i - m + 2 << '\n'; j = pi[j - 1]; }  // +1 转 1-based
    }
    for (int i = 0; i < m; ++i) cout << pi[i] << " \n"[i == m - 1];
}

/* ---------- 5. 自测 ---------- */
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    // solve_P3375();

    // demo
    string t = "abababacaba", p = "ababaca";
    cout << "pi(" << p << ") = ";
    for (int x : prefix_function(p)) cout << x << ' ';
    cout << "\nocc = ";
    for (int x : kmp_search(t, p)) cout << x << ' ';
    cout << "\nborders(ababa) = ";
    for (int x : borders("ababa")) cout << x << ' ';
    cout << "\nmin_period(ababab) = " << min_period("ababab");
    cout << "\nmin_period(abcab)  = " << min_period("abcab") << " (-1 表示无)";
    cout << '\n';
    return 0;
}
//O(n+m) 