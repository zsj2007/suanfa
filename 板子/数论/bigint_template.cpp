#include <bits/stdc++.h>
using namespace std;

// 【统一约定】仅支持非负整数；十进制倒序存储，每个元素 0~9。
// 123 = {3,2,1}，0 = {0}；除 0 外，最高位不能为 0。
using Big = vector<int>;
using ll = long long;

const int FFT_MAX_LEN = 1 << 21;
const int NAIVE_LIMIT = 64;

// 功能：去掉前导零；用法：trim(a)。
// 范围：由 0~9 构成的倒序数组；允许空数组，受内存限制。
void trim(Big& a)
{
    while (a.size() > 1 && a.back() == 0)
        a.pop_back();
    if (a.empty()) a.push_back(0);
}

// 功能：字符串转高精度；用法：Big a = readBig(s)。
// 范围：非空、只含十进制数字的字符串；允许前导零，受内存限制。
Big readBig(const string& s)
{
    Big a;
    a.reserve(s.size());
    for (auto it = s.rbegin(); it != s.rend(); ++it)
        a.push_back(*it - '0');
    trim(a);
    return a;
}

// 功能：输出高精度整数（不换行）；用法：printBig(a)。
// 范围：符合统一约定的 Big，受内存和输出量限制。
void printBig(const Big& a)
{
    for (auto it = a.rbegin(); it != a.rend(); ++it)
        cout << *it;
}

// 功能：高精度加法；用法：Big c = add(a,b)。
// 范围：任意非负 Big，受内存限制；O(max(n,m))。
Big add(const Big& a, const Big& b)
{
    Big c;
    size_t n = max(a.size(), b.size());
    c.reserve(n + 1);
    int carry = 0;
    for (size_t i = 0; i < n; ++i)
    {
        int t = carry;
        if (i < a.size()) t += a[i];
        if (i < b.size()) t += b[i];
        c.push_back(t % 10);
        carry = t / 10;
    }
    if (carry) c.push_back(carry);
    return c;
}

// 功能：高精度乘低精度；用法：Big c = mulSmall(a,123)。
// 范围：a 为非负 Big，0 <= b <= INT_MAX；O(n)（固定机器字长）。
Big mulSmall(const Big& a, int b)
{
    Big c;
    ll carry = 0;
    for (int digit : a)
    {
        ll t = 1LL * digit * b + carry;
        c.push_back(t % 10);
        carry = t / 10;
    }
    while (carry)
    {
        c.push_back(carry % 10);
        carry /= 10;
    }
    trim(c);
    return c;
}

// 功能：把非负卷积系数按十进制进位；用法：Big c = carry10(raw)。
// 范围：系数非负、每个系数 <= LLONG_MAX/2；受内存限制。
// 本模板产生的系数远小于该上限。O(系数个数 + 最高位额外进位数)。
Big carry10(const vector<ll>& raw)
{
    Big c;
    c.reserve(raw.size() + 1);
    ll carry = 0;
    for (ll x : raw)
    {
        ll t = x + carry;
        c.push_back(t % 10);
        carry = t / 10;
    }
    while (carry)
    {
        c.push_back(carry % 10);
        carry /= 10;
    }
    trim(c);
    return c;
}

// 功能：普通高精度乘法；用法：Big c = mulNaive(a,b)。
// 范围：非负 Big；O(n*m) 时间、O(n+m) 空间。
// 常用建议：n*m <= 10^7 次数位乘法；具体由时限决定。
Big mulNaive(const Big& a, const Big& b)
{
    if ((a.size() == 1 && a[0] == 0) ||
        (b.size() == 1 && b[0] == 0))
        return {0};

    vector<ll> c(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); ++i)
        for (size_t j = 0; j < b.size(); ++j)
            c[i + j] += 1LL * a[i] * b[j];
    return carry10(c);
}

// 功能：FFT 求两个数位数组的线性卷积，不负责进位。
// 用法：auto c = convolution(a,b)；c[k] = sum(a[i]*b[k-i])。
// 范围：每个系数为 0~9；n+m-1 <= 2^21；空数组返回空数组。
// 上限是本模板的长度限制，不是对浮点精度或评测时限的保证。
// O(L log L) 时间、O(L) 空间，L 为补零后的 2 的整数次幂。
vector<ll> convolution(const vector<int>& A,
                              const vector<int>& B)
{
    if (A.empty() || B.empty()) return {};
    size_t need = A.size() + B.size() - 1;
    if (need > FFT_MAX_LEN)
        throw length_error("FFT length exceeds template limit");

    using cd = complex<double>;
    const double PI = acos(-1.0);
    int len = 1;
    while (len < (int)need) len <<= 1;

    // 预计算单位根，避免长距离递推积累相位误差。
    vector<cd> roots(len / 2);
    for (int k = 0; k < len / 2; ++k)
    {
        double ang = 2.0 * PI * k / len;
        roots[k] = cd(cos(ang), sin(ang));
    }

    // 功能：FFT/IFFT 原地变换；用法：fft(a,false) / fft(a,true)。
    // 范围：a.size()==len，len 为 2 的整数次幂，len<=2^21。
    auto fft = [&](vector<cd>& a, bool invert)
    {
        int n = (int)a.size();
        // 位逆序置换
        for (int i = 1, j = 0; i < n; ++i)
        {
            int bit = n >> 1;
            while (j & bit)
            {
                j ^= bit;
                bit >>= 1;
            }
            j ^= bit;
            if (i < j) swap(a[i], a[j]);
        }

        // 蝶形运算
        for (int s = 2; s <= n; s <<= 1)
        {
            int half = s >> 1;
            int step = n / s;
            for (int i = 0; i < n; i += s)
                for (int j = 0; j < half; ++j)
                {
                    cd u = a[i + j];
                    cd v = a[i + j + half] * roots[j * step];
                    a[i + j] = u + v;
                    a[i + j + half] = u - v;
                }
        }

        // 逆变换等于正变换后反转 k=1..n-1 并除以 n。
        if (invert)
        {
            reverse(a.begin() + 1, a.end());
            for (cd& x : a) x /= n;
        }
    };

    vector<cd> a(len), b(len);
    for (size_t i = 0; i < A.size(); ++i) a[i] = A[i];
    for (size_t i = 0; i < B.size(); ++i) b[i] = B[i];

    fft(a, false);
    fft(b, false);
    for (int i = 0; i < len; ++i) a[i] *= b[i];
    fft(a, true);

    vector<ll> c(need);
    for (size_t i = 0; i < need; ++i)
        c[i] = llround(a[i].real());
    return c;
}

// 功能：FFT 优化的高精度乘法；用法：Big c = mulFFT(a,b)。
// 范围：非负 Big，n+m-1<=2^21；浮点计算可能存在舍入误差。
// 复杂度：O((n+m)log(n+m))，空间 O(n+m)。
Big mulFFT(const Big& a, const Big& b)
{
    if ((a.size() == 1 && a[0] == 0) ||
        (b.size() == 1 && b[0] == 0))
        return {0};
    return carry10(convolution(a, b));
}

// 功能：自动选择普通/FFT 乘法；用法：Big c = mul(a,b)。
// 范围：FFT 路径受 FFT_MAX_LEN 限制，普通路径受内存及耗时限制。
// 较短操作数不超过 64 位时用普通乘法（经验阈值，可按评测调整）。
Big mul(const Big& a, const Big& b)
{
    if (min(a.size(), b.size()) <= NAIVE_LIMIT)
        return mulNaive(a, b);
    return mulFFT(a, b);
}

// 功能：分治求多个高精度整数的乘积；用法：product(a,0,a.size())。
// 范围：半开区间 [l,r)，0<=l<=r<=a.size()，元素均为非负 Big。
// 空乘积为 1。保守长度条件：区间内各数位数之和 <= 2^21。
// 设总输入位数 S，平衡长度时约 O(S log S log k)；
// 按元素个数平衡时不要求各数等长，已固定每个数位数上限的题为 O(k log² k)。
Big product(const vector<Big>& a, size_t l, size_t r)
{
    if (l == r) return {1};
    if (r - l == 1) return a[l];
    size_t mid = l + (r - l) / 2;
    Big L = product(a, l, mid);
    Big R = product(a, mid, r);
    return mul(L, R);
}

// 例 1：两个高精度整数相乘（加法改为 add）。
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string s,t; cin >> s >> t;
    printBig(mul(readBig(s),readBig(t)));
    cout << '\n';
}

/*
例 2：n 个整数的乘积（分治）。如需使用，替换上面的 main 函数。
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin >> n;
    vector<Big> a(n);
    for (int i=0;i<n;++i) {
        string s; cin >> s; a[i]=readBig(s);
    }
    printBig(product(a,0,a.size()));
    cout << '\n';
}
*/
