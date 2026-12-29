#include <bits/stdc++.h>
using namespace std;

using Big = vector<int>;

// 去除前导零（倒序存储，所以删除末尾的0）
void trim(Big &a) {
    while (a.size() > 1 && a.back() == 0)
        a.pop_back();
}

// 字符串转高精度整数
Big readBig(const string &s) {
    Big a;
    for (int i = (int)s.size() - 1; i >= 0; i--)
        a.push_back(s[i] - '0');

    trim(a);
    return a;
}

// 输出高精度整数
void printBig(const Big &a) {
    for (int i = (int)a.size() - 1; i >= 0; i--)
        cout << a[i];
}

// 比较大小
// a>b 返回1，a=b 返回0，a<b 返回-1
int cmp(const Big &a, const Big &b) {
    if (a.size() != b.size())
        return a.size() < b.size() ? -1 : 1;

    for (int i = (int)a.size() - 1; i >= 0; i--) {
        if (a[i] != b[i])
            return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}

// 高精度加法：a+b
Big add(const Big &a, const Big &b) {
    Big c;
    int carry = 0;

    for (int i = 0; i < (int)max(a.size(), b.size()) || carry; i++) {
        int x = carry;

        if (i < (int)a.size()) x += a[i];
        if (i < (int)b.size()) x += b[i];

        c.push_back(x % 10);
        carry = x / 10;
    }

    trim(c);
    return c;
}

// 高精度减法：a-b，要求a>=b
Big sub(const Big &a, const Big &b) {
    Big c;
    int borrow = 0;

    for (int i = 0; i < (int)a.size(); i++) {
        int x = a[i] - borrow;

        if (i < (int)b.size()) x -= b[i];

        borrow = (x < 0);
        if (borrow) x += 10;

        c.push_back(x);
    }

    trim(c);
    return c;
}

// 高精度乘法：a*b
Big mul(const Big &a, const Big &b) {
    Big c(a.size() + b.size(), 0);

    for (int i = 0; i < (int)a.size(); i++) {
        int carry = 0;

        for (int j = 0; j < (int)b.size(); j++) {
            int x = c[i+j] + a[i] * b[j] + carry;

            c[i+j] = x % 10;
            carry = x / 10;
        }

        c[i + b.size()] += carry;
    }

    trim(c);
    return c;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    Big a = readBig(s);
    Big b = readBig(t);

    // 加法
    printBig(add(a, b));
    cout << '\n';

    // 减法（允许结果为负）
    if (cmp(a, b) < 0) {
        cout << '-';
        printBig(sub(b, a));
    }
    else {
        printBig(sub(a, b));
    }
    cout << '\n';

    // 乘法
    printBig(mul(a, b));
    cout << '\n';

    return 0;
}