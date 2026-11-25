#include <stdio.h>
#include <string.h>

#define N 1000000

// is_prime[i]：i是不是素数
// primes[]：存找到的所有素数
// minp[i]：i的最小质因子
int is_prime[N];
int primes[N];
int minp[N];
int cnt;  // 素数个数

void euler_sieve(int n)
{
    memset(is_prime, 1, sizeof(is_prime));
    is_prime[0] = is_prime[1] = 0;
    cnt = 0;

    for (int i = 2; i <= n; i++)
    {
        // 1. i是素数
        if (is_prime[i])
        {
            primes[cnt++] = i;
            minp[i] = i;  // 素数的最小质因子是自己
        }

        // 2. 枚举已有素数 primes[j]
        for (int j = 0; j < cnt; j++)
        {
            int p = primes[j];
            if (1LL * i * p > n) break;

            // 标记为合数
            is_prime[i * p] = 0;
            // 记录 i*p 的最小质因子就是 p
            minp[i * p] = p;

            // 核心：i % p == 0 直接 break
            if (i % p == 0)
                break;
        }
    }
}

int main()
{
    euler_sieve(100000);

    printf("所有素数：\n");
    for (int i = 0; i < cnt; i++)
        printf("%d ", primes[i]);
    printf("\n");

   /* printf("每个数的最小质因子：\n");
    for (int i = 2; i <= 30; i++)
        printf("%d 的最小质因子：%d\n", i, minp[i]);*/ 

    return 0;
}

