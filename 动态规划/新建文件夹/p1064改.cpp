#include <stdio.h>
#include <string.h>

int dp[3205];
int tmp[3205];
int mv[65], mp[65], mq[65];
int zhu_v[65], zhu_p[65];
int zhu_fu[65];               // 每个主件的附件数量
int fu_v[65][5], fu_p[65][5];
int id[65];                   // 原始编号 → 主件新编号
int n, m;

int main() {
    scanf("%d %d", &n, &m);
    n=n/10;
    for (int i = 1; i <= m; i++)
        scanf("%d %d %d", &mv[i], &mp[i], &mq[i]);

    // 分离主件（建立映射）
    int cnt = 0;
    for (int i = 1; i <= m; i++) {
        if (mq[i] == 0) {
            id[i] = ++cnt;
            zhu_v[cnt] = mv[i]/10;
            zhu_p[cnt] = mp[i];
        }
    }

    // 分离附件（用映射）
    for (int i = 1; i <= m; i++) {
        if (mq[i] != 0) {
            int belong = id[mq[i]];             // ✅ 原始编号 → 主件新编号
            int k = zhu_fu[belong]++;
            fu_v[belong][k] = mv[i]/10;
            fu_p[belong][k] = mp[i];
        }
    }

    // 分组背包
    for (int i = 1; i <= cnt; i++) {
        int cap = n - zhu_v[i];

        // ✅ 清空 tmp（只清要用到的部分）
        for (int t = 0; t <= cap; t++) tmp[t] = 0;

        // Step 1：对附件跑 01 背包
        for (int k = 0; k < zhu_fu[i]; k++) {
            for (int j = cap; j >= fu_v[i][k]; j--) {
                int val = tmp[j - fu_v[i][k]] + fu_v[i][k] * fu_p[i][k];
                if (tmp[j] < val)
                    tmp[j] = val;
            }
        }

        // Step 2：合并主件到总 DP
        for (int j = n; j >= 0; j--) {
            for (int k = 0; k <= cap && k <= j - zhu_v[i]; k++) {
                int val = dp[j - zhu_v[i] - k] + zhu_v[i] * zhu_p[i] + tmp[k];
                if (dp[j] < val)
                    dp[j] = val;
            }
        }
    }

    printf("%d\n", 10*dp[n]);
    return 0;
}

