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

vector<int> st(200005,0),so(200005,0),sb(200005,0),sy(200005,0);
vector<int>s0t(200005,0),s0o(200005,0),s0b(200005,0),s0y(200005,0);
vector<int>ans(200005,0);
int answ;

int main()
{
    int T;
    cin>>T;
    while(T>0)
    {
        T--;
        string s,s0;
        cin>>s0>>s;
        int K;
        cin>>K;
        answ=0;
         int m=s.size();
        int n=s0.size();
        reverse(s.begin(),s.end());
        st.assign(m, 0);
        so.assign(m, 0);
        sb.assign(m, 0);
        sy.assign(m, 0);

        s0t.assign(n, 0);
        s0o.assign(n, 0);
        s0b.assign(n, 0);
        s0y.assign(n, 0);
        for(int i=0;i<s0.size();i++)
        {
            if(s0[i]=='T')
            s0t[i]=1;
            else if(s0[i]=='O')
            s0o[i]=1;
            else if(s0[i]=='B')
            s0b[i]=1;
            else if(s0[i]=='Y')
            s0y[i]=1;
        }
        for(int i=0;i<s.size();i++)
        {
            if(s[i]=='T')
            st[i]=1;
            else if(s[i]=='O')
            so[i]=1;
            else if(s[i]=='B')
            sb[i]=1;
            else if(s[i]=='Y')
            sy[i]=1;
        }
       
        
        auto c1=convolution(s0t,st);
        auto c2=convolution(s0o,so);
        auto c3=convolution(s0b,sb);
        auto c4=convolution(s0y,sy);
        for(int i=m-1;i<=n-1;i++)
        {
            ans[i]=c1[i]+c2[i]+c3[i]+c4[i];
            if(m-ans[i]<=K)
            answ++;
        }
        cout<<answ<<endl;
    }
    return 0;
}