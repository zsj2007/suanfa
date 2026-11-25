/*#include<stdio.h>
#include<stdlib.h>
typedef struct node
{
    int price;
    int im;
    node* left;
    node* right;
}node;
node* obj[70];
int dp[32005];

int n,m;
void zero_one(int pr,int im)
{
    for(int i=n;i>=pr;i-=10)
    {
        if(dp[i]<dp[i-pr]+pr*im)
        {
            dp[i]=dp[i-pr]+pr*im;
        }
    }
}
int main()
{
    scanf("%d %d",&n,&m);
    int tmp=0;
    for(int i=0;i<m;i++)
    {
        int id,price,im;
        scanf("%d %d %d",&price,&im,&id);
       {
        if(id==0)
        {
            obj[tmp]->im=im;
            obj[tmp]->price=price;
            tmp++;

        }
        else
        {
            if(obj[id-1]->left==NULL)
            {
                obj[id-1]->left=(node*)malloc(sizeof(node));
                obj[id-1]->left->im=im;
                obj[id-1]->left->price=price;
            }
            else
            {
                obj[id-1]->right=(node*)malloc(sizeof(node));
                obj[id-1]->right->im=im;
                obj[id-1]->right->price=price;
            }
        }


       }

    }

}*/
#include <stdio.h>
#include <string.h>

int mv[65], mp[65];
int att_cnt[65];               // 每个主件的附件个数
int att_cost[65][65];          // att_cost[i][k] 主件i的第k个附件的价格
int att_val[65][65];           // att_val[i][k]  主件i的第k个附件的价值
int dp[32005];
int n, m;

int main() {
    scanf("%d %d", &n, &m);

    int v[65], p[65], q[65];
    for (int i = 1; i <= m; i++)
        scanf("%d %d %d", &v[i], &p[i], &q[i]);

    // 分离主件与附件
    int cnt = 0;
    int id[65] = {0};
    for (int i = 1; i <= m; i++) {
        if (q[i] == 0) {
            id[i] = ++cnt;
            mv[cnt] = v[i];
            mp[cnt] = v[i] * p[i];
        }
    }
    for (int i = 1; i <= m; i++) {
        if (q[i] != 0) {
            int belong = id[q[i]];
            int k = ++att_cnt[belong];
            att_cost[belong][k] = v[i];
            att_val[belong][k] = v[i] * p[i];
        }
    }

    // 分组背包：对每个主件
    for (int i = 1; i <= cnt; i++) {
        // Step 1：对附件跑 01 背包，容量 = n - mv[i]
        int cap = n - mv[i];
        int tmp[32005] = {0};
        for (int k = 1; k <= att_cnt[i]; k++) {
            for (int j = cap; j >= att_cost[i][k]; j--) {
                if (tmp[j] < tmp[j - att_cost[i][k]] + att_val[i][k])
                    tmp[j] = tmp[j - att_cost[i][k]] + att_val[i][k];
            }
        }

        // Step 2：把主件和附件组合合并到总 DP
        for (int j = n; j >= 0; j--) {
            for (int k = 0; k <= cap && k <= j - mv[i]; k++) {
                if (dp[j] < dp[j - mv[i] - k] + mp[i] + tmp[k])
                    dp[j] = dp[j - mv[i] - k] + mp[i] + tmp[k];
            }
        }
    }

    printf("%d\n", dp[n]);
    return 0;
}

