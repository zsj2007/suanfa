#include <stdio.h>
#define max(a,b) (a>b?a:b)

int dp[1005];

int main()  
{
    int T, n;
    scanf("%d%d", &T, &n);
    for(int i = 1; i <= n; i++)
    {
        int w, v;
        scanf("%d%d", &w, &v);
        // 01背包：容量倒序
        for(int j = T; j >= w; j--)
        {
            dp[j] = max(dp[j], dp[j - w] + v);
        }
    }
    printf("%d\n", dp[T]);
    return 0;
}
 