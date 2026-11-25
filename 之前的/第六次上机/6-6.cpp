#include <stdio.h>
#define ll long long
#define MOD 998244353
#define MAXLEN 1000005
#define min(a, b) ((a) < (b) ? (a) : (b))
ll a[MAXLEN];
int main()
{
int n;
ll dp[2];
scanf("%d", &n);
for(int i = 1; i <= n; i ++) scanf("%lld", &a[i]);
dp[1] = 1ll;
for(int i = 2; i <= n; i ++){
// 由于我们只需要两个状态即可，这种模 2 的做法可以借鉴
int cur = i % 2, pre = (i - 1) % 2;
dp[cur] = (dp[pre] * min(a[i], a[i - 1])) % MOD;
}//滚动数组
printf("%lld\n", dp[n % 2]);
return 0;
}