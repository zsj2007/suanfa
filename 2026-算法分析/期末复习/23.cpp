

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


int main()
{
    int n,m,T;
    vector<int> A(200005,0);
    vector<int> B(200005,0);
    cin>>n>>m>>T;
    for(int i=0;i<n;i++)
    {
        int a,c;
        cin>>a>>c;
        A[a]=c;

    }
    for(int i=0;i<m;i++)
    {
        int a,c;
        cin>>a>>c;
        B[a]=c;
    }
    auto C=convolution(A,B);
    int ans=0;
    for(int i=0;i<C.size();i++)
    {
        if(abs(C[i])>=T)
        ans++;
    }
    cout<<ans<<endl;
    return 0;
}