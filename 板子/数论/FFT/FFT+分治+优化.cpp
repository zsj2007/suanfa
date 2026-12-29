#include <bits/stdc++.h>
using namespace std;

/*
    通用整数卷积板子

    输入：长度分别为 n、m 的两个整数数组
    输出：长度为 n+m-1 的 vector<long long>
    
    C[k] = sum(A[i]*B[j]), i+j=k

    时间复杂度：O((n+m)log(n+m))
    空间复杂度：O(n+m)
    注意：系数过大时可能存在浮点精度误差
*/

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
        c[i] = llround(a[i].real());

    return c;
}

/***************** 以下为本题代码 *****************/

using Big = vector<int>;

int num[20005];

// 普通整数转高精度整数（低位在前）
Big readBig(int x)
{
    Big a;

    do
    {
        a.push_back(x % 10);
        x /= 10;
    } while (x);

    return a;
}

// 去除前导零
void trim(Big& a)
{
    while (a.size() > 1 && a.back() == 0)
        a.pop_back();
}

// 高精度乘法：卷积 + 进位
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

// 分治求区间内所有整数的乘积
Big solve(int l, int r)
{
    if (l == r)
        return readBig(num[l]);

    int mid = (l + r) / 2;

    Big a = solve(l, mid);
    Big b = solve(mid + 1, r);

    return mulFFT(a, b);
}

// 输出高精度整数
void printBig(const Big& a)
{
    for (int i = (int)a.size() - 1; i >= 0; i--)
        cout << a[i];

    cout << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    for (int i = 1; i <= n; i++)
        cin >> num[i];

    printBig(solve(1, n));

    return 0;
}