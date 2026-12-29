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
using CD = complex<double>;
const double PI = acos(-1.0);

// invert=false：正变换
// invert=true ：逆变换
void fft(vector<CD>& a, bool invert) {
    int n = a.size();

    // 二进制位逆序置换
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;

        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }

        j ^= bit;

        if (i < j)
            swap(a[i], a[j]);
    }

    // 迭代分治，蝶形运算
    for (int len = 2; len <= n; len <<= 1) {

        double ang = 2 * PI / len;

        if (invert)
            ang = -ang;

        CD wn(cos(ang), sin(ang));

        for (int i = 0; i < n; i += len) {

            CD w(1, 0);

            for (int j = 0; j < len / 2; j++) {

                CD u = a[i + j];
                CD v = w * a[i + j + len / 2];

                a[i + j] = u + v;
                a[i + j + len / 2] = u - v;

                w *= wn;
            }
        }
    }

    // 逆变换需要除以n
    if (invert) {
        for (auto& x : a)
            x /= n;
    }
}
// 高精度FFT乘法：a*b
Big mulFFT(const Big& a, const Big& b) {

    int n = a.size();
    int m = b.size();

    // 补零到2的整数次幂
    int len = 1;

    while (len < n + m - 1)
        len <<= 1;

    vector<CD> fa(len), fb(len);

    for (int i = 0; i < n; i++)
        fa[i] = a[i];

    for (int i = 0; i < m; i++)
        fb[i] = b[i];

    // 系数表示 -> 点值表示
    fft(fa, false);
    fft(fb, false);

    // 对应点值相乘
    for (int i = 0; i < len; i++)
        fa[i] *= fb[i];

    // 点值表示 -> 系数表示
    fft(fa, true);

    // 四舍五入、进位
    Big c;
    long long carry = 0;

    for (int i = 0; i < n + m - 1; i++) {
        long long x = llround(fa[i].real()) + carry;

        c.push_back(x % 10);
        carry = x / 10;
    }

    while (carry) {
        c.push_back(carry % 10);
        carry /= 10;
    }

    trim(c);
    return c;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t,u;
    cin >> s >> t>>u;

    Big a = readBig(s);
    Big b = readBig(t);
    Big c=readBig(u);


// FFT高精度乘法
Big d=mulFFT(a,b);
    if(c.size()==d.size())
    {
        int flag=0;
        for(int i=0;i<c.size();i++)
        {
            if(c[i]!=d[i])
            {
                printBig(d);
                flag=1;
                break;
            }
        }
        if(flag==0)
        cout<<"Yes!"<<endl;
    }
    else
    {
        printBig(d);
    }

    return 0;
}