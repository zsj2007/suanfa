#include <cstdio>
#include <algorithm>

// ========== 递归版 ==========
int stein_rec(int a, int b) {
    if (a < b) std::swap(a, b);  // 保证 a ≥ b  //c语言实现的时候也不需要指针，我不交换本来的ab，只是在递归函数内部交换这个副本 
    if (b == 0) return a;        // 递归出口

    if (!(a & 1) && !(b & 1))
        // 情形1：a, b 都是偶数
        return stein_rec(a >> 1, b >> 1) << 1;
    else if (!(a & 1) && (b & 1))
        // 情形2：a 偶 b 奇
        return stein_rec(a >> 1, b);
    else if ((a & 1) && !(b & 1))
        // 情形3：a 奇 b 偶
        return stein_rec(a, b >> 1);
    else
        // 情形4：a, b 都是奇数
        return stein_rec(a - b, b);
}

// ========== 迭代版 ==========
int stein_iter(int a, int b) {
    int k = 1;

    // 步骤1：先提取所有公因子 2
    while (!(a & 1) && !(b & 1)) {
        k <<= 1;       // 记录 2 的幂次
        a >>= 1;
        b >>= 1;
    }

    // 步骤2：把各自剩余的 2 因子去掉
    while (!(a & 1)) a >>= 1;
    while (!(b & 1)) b >>= 1;

    // 步骤3：更相减损，直到相等
    while (a != b) {
        if (a < b) std::swap(a, b);
        a -= b;
        // 减完之后如果变偶数，立刻把 2 因子去掉（加速）
        while (!(a & 1)) a >>= 1;
    }

    return k * a;   // 乘回之前提取的公因子 2
}

// ========== 测试 ==========
int main() {
    int a, b;
    scanf("%d%d", &a, &b);

    printf("递归版 gcd(%d, %d) = %d\n", a, b, stein_rec(a, b));
    printf("迭代版 gcd(%d, %d) = %d\n", a, b, stein_iter(a, b));

    return 0;
}
