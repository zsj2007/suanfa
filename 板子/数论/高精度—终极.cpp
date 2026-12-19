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
inline Big mulFFT(const Big& a, const Big& b)
{
    if ((a.size() == 1 && a[0] == 0) ||
        (b.size() == 1 && b[0] == 0))
        return {0};
    return carry10(convolution(a, b));
}

// 功能：自动选择普通/FFT 乘法；用法：Big c = mul(a,b)。
// 范围：FFT 路径受 FFT_MAX_LEN 限制，普通路径受内存及耗时限制。
// 较短操作数不超过 64 位时用普通乘法（经验阈值，可按评测调整）。
inline Big mul(const Big& a, const Big& b)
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
inline Big product(const vector<Big>& a, size_t l, size_t r)
{
    if (l == r) return {1};
    if (r - l == 1) return a[l];
    size_t mid = l + (r - l) / 2;
    Big L = product(a, l, mid);
    Big R = product(a, mid, r);
    return mul(L, R);
}

/*
例 1：两个高精度整数相乘（加法改为 add）。
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    string s,t; cin >> s >> t;
    printBig(mul(readBig(s),readBig(t)));
    cout << '\n';
}

例 2：n 个整数的乘积（分治）。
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