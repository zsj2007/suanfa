/*函数性质
- 输入：两个整数数组，长度分别为 \(n,m\)。
- 输出：长度为 \(n+m-1\) 的 vector<long long>。
- 时间复杂度：\(O((n+m)\log(n+m))\)。
- 空间复杂度：\(O(n+m)\)。
- 系数过大时可能存在浮点精度误差。
以后直接把这个函数当作卷积板子即可：
*/










#include <bits/stdc++.h>
using namespace std;

vector<long long> convolution(const vector<int>& A,
                              const vector<int>& B)
{
    using cd = complex<double>;
    const double PI = acos(-1.0);

    if (A.empty() || B.empty())
        return {};

    // FFT / IFFT
    auto fft = [&](vector<cd>& a, bool invert)
    {
        int n = a.size();

        // 位逆序置换
        for (int i = 1, j = 0; i < n; i++)
        {
            int bit = n >> 1;
            while (j & bit)
            {
                j ^= bit;
                bit >>= 1;
            }
            j ^= bit;

            if (i < j)
                swap(a[i], a[j]);
        }

        // 蝶形运算
        for (int len = 2; len <= n; len <<= 1)
        {
            double ang = 2 * PI / len * (invert ? -1 : 1);
            cd wn(cos(ang), sin(ang));

            for (int i = 0; i < n; i += len)
            {
                cd w(1, 0);

                for (int j = 0; j < len / 2; j++)
                {
                    cd u = a[i + j];
                    cd v = w * a[i + j + len / 2];

                    a[i + j] = u + v;
                    a[i + j + len / 2] = u - v;

                    w *= wn;
                }
            }
        }

        // IFFT 归一化
        if (invert)
            for (auto& x : a)
                x /= n;
    };

    // 确定卷积长度
    int n = A.size(), m = B.size();
    int len = 1;

    while (len < n + m - 1)
        len <<= 1;

    // 构造复数数组
    vector<cd> a(len), b(len);

    for (int i = 0; i < n; i++)
        a[i] = A[i];

    for (int i = 0; i < m; i++)
        b[i] = B[i];

    // FFT
    fft(a, false);
    fft(b, false);

    // 点值相乘
    for (int i = 0; i < len; i++)
        a[i] *= b[i];

    // IFFT
    fft(a, true);

    // 返回整数卷积结果
    vector<long long> c(n + m - 1);

    for (int i = 0; i < n + m - 1; i++)
        c[i] = llround(a[i].real());//这是四舍五入函数，因为单位根是double,可能有精度问题。并且结果是负数时候，不能+0.5然后强行转int,因为这个转换是向0取整

    return c;
}
vector<vector<int>> num(20005,vector<int>(11,0));
int n;
using Big = vector<int>;
// 去除前导零（倒序存储，所以删除末尾的0）
void trim(Big& a) {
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
Big mulFFT(const Big& a, const Big& b)
{
    auto c = convolution(a, b);

    Big res;
    long long carry = 0;

    for (auto x : c)
    {
        x += carry;

        res.push_back(x % 10);
        carry = x / 10;
    }

    // 处理剩余进位
    while (carry)
    {
        res.push_back(carry % 10);
        carry /= 10;
    }

    trim(res);

    return res;
}
Big mulfen(int l,int r)
{
    if(l==r)
    return num[l];
    int mid=(l+r)/2;
    Big a=mulfen(l,mid);
    Big b=mulfen(mid+1,r);
    Big c=mulFFT(a,b);
    return c;


}
// 输出高精度整数
void printBig(const Big &a) {
    for (int i = (int)a.size() - 1; i >= 0; i--)
        cout << a[i];
}
int main()
{
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        string s;
        cin>>s;

        num[i]=readBig(s);
    }
    printBig(mulfen(1,n));
    return 0;
}