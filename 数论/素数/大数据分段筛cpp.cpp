#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * 分段筛 + 欧拉素数筛
 * 用途：筛出区间 [L, R] 内的所有素数
 *
 * 第 1 步：先用欧拉筛求出 <= 50000 的所有素数
 * 第 2 步：用这些素数去筛 [L, R] 中的倍数
 */

#define MAXP 50000   // sqrt(2^31 - 1) < 50000

int basePrimes[MAXP];   // 存放小素数
int primeCnt = 0;       // 小素数个数

/*
 * 欧拉素数筛（线性筛）
 * 作用：求出 2 ~ n 中的所有素数
 */
void euler_sieve(int n) {
    unsigned char *isComp = (unsigned char *)calloc(n + 1, sizeof(unsigned char));
    if (isComp == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    primeCnt = 0;

    for (int i = 2; i <= n; ++i) {
        // 如果 i 没被标记过，说明它是素数
        if (!isComp[i]) {
            basePrimes[primeCnt++] = i;
        }

        // 用已知素数去标记 i 的倍数
        for (int j = 0; j < primeCnt; ++j) {
            long long p = basePrimes[j];
            long long v = 1LL * i * p;

            // 超出范围就停止
            if (v > n) break;

            isComp[v] = 1;

            /*
             * 关键：如果 p 是 i 的最小素因子，
             * 那么后面的更大素数不需要再继续乘了，
             * 因为每个合数只会被它的最小素因子筛到一次
             */
            if (i % p == 0) break;
        }
    }

    free(isComp);
}

/*
 * 分段筛：筛出 [L, R] 内的所有素数
 * 假设 L, R 为非负整数，且 L <= R
 */
void segmented_sieve(long long L, long long R) {
    long long len = R - L + 1;

    // 标记 [L, R] 中每个数是否可能为素数
    unsigned char *isPrime = (unsigned char *)malloc(len * sizeof(unsigned char));
    if (isPrime == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    // 初始全部认为是素数
    memset(isPrime, 1, len);

    // 0 和 1 不是素数
    for (long long x = L; x <= R && x < 2; ++x) {
        isPrime[x - L] = 0;
    }

    // 用小素数筛掉区间内的合数
    for (int i = 0; i < primeCnt; ++i) {
        long long p = basePrimes[i];

        // 如果 p * p > R，后面的素数无需再筛
        if (p > R / p) break;

        /*
         * 找到 [L, R] 中第一个 p 的倍数：
         * ceil(L / p) * p
         *
         * 但至少要从 2*p 开始，
         * 因为 p 本身是素数，不能被标记掉
         */
        long long start = (L + p - 1) / p * p;
        if (start < 2 * p) start = 2 * p;

        // 把所有 p 的倍数标记为合数
        for (long long j = start; j <= R; j += p) {
            isPrime[j - L] = 0;
        }
    }

    // 输出区间内的素数
    for (long long i = 0; i < len; ++i) {
        if (isPrime[i]) {
            printf("%lld\n", L + i);
        }
    }

    free(isPrime);
}

int main() {
    long long L, R;

    // 输入区间 [L, R]
    // 例如：1 100
    scanf("%lld %lld", &L, &R);

    // 第 1 步：欧拉筛求出 50000 以内的素数
    euler_sieve(MAXP);

    // 第 2 步：分段筛区间 [L, R]
    segmented_sieve(L, R);

    return 0;
}
