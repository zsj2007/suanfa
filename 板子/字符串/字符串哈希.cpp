#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;

// 双哈希模数
const int MOD[2] = {1000000007, 1000000009};

// 随机底数，所有Hash对象必须共用
mt19937 rng(
    chrono::steady_clock::now().time_since_epoch().count()
);

const int BASE[2] = {
    uniform_int_distribution<int>(256, MOD[0] - 2)(rng),
    uniform_int_distribution<int>(256, MOD[1] - 2)(rng)
};

struct Hash {
    int n;
    string s;

    vector<array<int, 2>> h;  // 正向哈希
    vector<array<int, 2>> rh; // 反向哈希
    vector<array<int, 2>> p;  // BASE的各次幂

    // 初始化：O(n)
    // 传入普通字符串，内部自动转成1下标
    Hash(const string &str) {
        n = str.size();
        s = " " + str;

        string rev = str;
        reverse(rev.begin(), rev.end());
        rev = " " + rev;

        h.resize(n + 1);
        rh.resize(n + 1);
        p.resize(n + 1);

        p[0] = {1, 1};

        for (int i = 1; i <= n; i++) {
            for (int k = 0; k < 2; k++) {
                p[i][k] =
                    (ll)p[i - 1][k] * BASE[k] % MOD[k];

                h[i][k] =
                    ((ll)h[i - 1][k] * BASE[k]
                    + (unsigned char)s[i] + 1) % MOD[k];

                rh[i][k] =
                    ((ll)rh[i - 1][k] * BASE[k]
                    + (unsigned char)rev[i] + 1) % MOD[k];
            }
        }
    }

    // 将两个32位哈希值打包为一个64位整数
    // 方便使用unordered_map和unordered_set
    ull pack(int x, int y) const {
        return ((ull)x << 32) | (ull)y;
    }

    // 通用区间哈希：O(1)
    ull query(const vector<array<int, 2>> &v,
              int l, int r) const {
        if (l > r)
            return 0;

        int len = r - l + 1;
        int res[2];

        for (int k = 0; k < 2; k++) {
            res[k] = (
                v[r][k]
                - (ll)v[l - 1][k] * p[len][k] % MOD[k]
                + MOD[k]
            ) % MOD[k];
        }

        return pack(res[0], res[1]);
    }

    // 正向子串哈希：O(1)
    ull get(int l, int r) const {
        return query(h, l, r);
    }

    // 子串反转后的哈希：O(1)
    ull getReverse(int l, int r) const {
        return query(rh, n - r + 1, n - l + 1);
    }

    // 判断同一个字符串的两个子串是否相等：O(1)
    bool equal(int l1, int r1, int l2, int r2) const {
        return r1 - l1 == r2 - l2
            && get(l1, r1) == get(l2, r2);
    }

    // 判断两个不同字符串的子串是否相等：O(1)
    bool equal(const Hash &b,
               int l1, int r1, int l2, int r2) const {
        return r1 - l1 == r2 - l2
            && get(l1, r1) == b.get(l2, r2);
    }

    // 判断区间[l,r]是否为回文串：O(1)
    bool isPalindrome(int l, int r) const {
        return get(l, r) == getReverse(l, r);
    }

    // 最长公共前缀LCP：O(log n)
    // 比较当前字符串从i开始的后缀与b从j开始的后缀
    // limit用于限制最大匹配长度
    int lcp(const Hash &b, int i, int j,
            int limit = INT_MAX) const {
        int l = 0;
        int r = min({n - i + 1, b.n - j + 1, limit});

        while (l < r) {
            int mid = l + (r - l + 1) / 2;

            if (get(i, i + mid - 1)
                == b.get(j, j + mid - 1))
                l = mid;
            else
                r = mid - 1;
        }

        return l;
    }

    // 最长公共后缀：O(log n)
    // 比较分别以i和j结尾的两个前缀
    int lcs(const Hash &b, int i, int j,
            int limit = INT_MAX) const {
        int l = 0;
        int r = min({i, j, limit});

        while (l < r) {
            int mid = l + (r - l + 1) / 2;

            if (get(i - mid + 1, i)
                == b.get(j - mid + 1, j))
                l = mid;
            else
                r = mid - 1;
        }

        return l;
    }

    // 比较两个子串的字典序：O(log n)
    // 返回-1：当前子串较小
    // 返回 0：相等
    // 返回 1：当前子串较大
    int compare(const Hash &b,
                int l1, int r1, int l2, int r2) const {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;

        int k = lcp(b, l1, l2, min(len1, len2));

        // 某个子串已经完全匹配
        if (k == min(len1, len2)) {
            if (len1 == len2) return 0;
            return len1 < len2 ? -1 : 1;
        }

        // 比较第一个不同的字符
        return (unsigned char)s[l1 + k]
             < (unsigned char)b.s[l2 + k] ? -1 : 1;
    }
};