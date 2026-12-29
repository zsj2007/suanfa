#include<bits/stdc++.h>
using namespace std;

/*
    区间DP：配对消除问题

    dp[l][r]：
    完全消除区间[l,r]时，最大单次消除代价的最小值。

    固定左端点l，枚举与其配对的位置k。

    消除[l,r]分为三个部分：
    1. 消除[l+1,k-1]
    2. 消除l和k
    3. 消除[k+1,r]

    当前配对方案取三者代价的最大值。
    所有配对方案之间取最小值。

    空区间代价为0。
    只需要枚举偶数长度的区间。

    时间复杂度：O(n^3)
    空间复杂度：O(n^2)
*/

const int M=805;
const int INF=1e9;

int n;
int cost[M][M];
int dp[M][M];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;

    // 只输入奇偶性不同的位置之间的代价
    for(int i=1;i<n;i++)
        for(int j=i+1;j<=n;j+=2)
            cin>>cost[i][j];

    // 全局数组初始化为0
    // 空区间dp[i][i-1]=0

    // 枚举区间长度，只考虑偶数长度
    for(int len=2;len<=n;len+=2)
    {
        for(int l=1;l+len-1<=n;l++)
        {
            int r=l+len-1;

            dp[l][r]=INF;

            // 枚举与最左端点l配对的位置k
            for(int k=l+1;k<=r;k+=2)
            {
                int temp=max({
                    dp[l+1][k-1],
                    cost[l][k],
                    dp[k+1][r]
                });

                dp[l][r]=min(dp[l][r],temp);
            }
        }
    }

    cout<<dp[1][n]<<'\n';

    return 0;
}