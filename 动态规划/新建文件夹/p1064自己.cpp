#include <stdio.h>
int dp[32005];
int tmp[32005];
int mv[65], mp[65],mq[65];
int zhu_v[65], zhu_p[65];
int zhu_fu[65];
int fu_v[65][5],fu_p[65][5];
int n, m;
int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= m; i++)
        scanf("%d %d %d", &mv[i], &mp[i], &mq[i]);
    int cnt = 0;
    for (int i = 1; i <= m; i++) {
        if (mq[i] == 0) {
            cnt++;
            zhu_v[cnt] = mv[i];
            zhu_p[cnt] = mp[i];
        }
        else{
            int belong = mq[i];
            int k = zhu_fu[belong]++;
            fu_v[belong][k] = mv[i];
            fu_p[belong][k] = mp[i];
        }
    
}
    for (int i = 1; i <= cnt; i++) {
        for(int j = 0; j <= n; j++)
            tmp[j] = 0;
        int cap = n - zhu_v[i];
        for (int k = 1; k <= zhu_fu[i]; k++) {
            for (int j = cap; j >= fu_v[i][k]; j--) {
                if (tmp[j] < tmp[j - fu_v[i][k]] + fu_p[i][k]*fu_v[i][k])
                    tmp[j] = tmp[j - fu_v[i][k]] + fu_p[i][k]*fu_v[i][k];
            }
        }
        for (int j = n; j >= 0; j--) {
            for (int k = 0; k <= cap && k <= j - zhu_v[i]; k++) {
                if (dp[j] < dp[j - zhu_v[i] - k] + zhu_p[i]*zhu_v[i] + tmp[k])
                    dp[j] = dp[j - zhu_v[i] - k] + zhu_p[i]*zhu_v[i] + tmp[k];
            }
        }
    }
    printf("%d", dp[n]);
    return 0;
}

