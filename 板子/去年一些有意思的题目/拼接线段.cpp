#include<bits/stdc++.h>
using namespace std;

/*
    模型：线性DP + 背包 / DAG分层DP

    每条线段有四个属性：
    x：起点
    w：长度
    f：价值
    c：费用

    要求：
    1. 恰好铺满[0,L]，不能重叠、不能留空
    2. 总费用不超过B
    3. 最大化总价值

    DP状态：
    dp[i][j]：恰好铺到位置i，恰好花费j的最大价值
    增加费用这一维，是为了保留不同费用下的最优方案。

    状态转移：
    dp[x+w][j] = max(dp[x+w][j], dp[x][j-c]+f)

    遍历顺序：
    按线段起点从小到大排序，保证来源状态先被计算。
    因为线段长度大于0，所以状态转移不存在环。

    时间复杂度：O(nlogn+nB)
    空间复杂度：O(LB)
*/

const int M=1005;

int L,n,B;
int dp[M][M];

struct Node
{
    int x,w,f,c;
}a[10005];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>L>>n>>B;

    for(int i=1;i<=n;i++)
        cin>>a[i].x>>a[i].w>>a[i].f>>a[i].c;

    // 按起点排序，相当于按照拓扑顺序处理线段
    sort(a+1,a+n+1,[](Node a,Node b)
    {
        return a.x<b.x;
    });

    // 必须恰好覆盖，因此不能全部初始化为0
    // -1表示该状态不可达
    memset(dp,-1,sizeof(dp));
    dp[0][0]=0;

    // 枚举每一条线段
    for(int i=1;i<=n;i++)
    {
        int x=a[i].x;
        int w=a[i].w;
        int f=a[i].f;
        int c=a[i].c;

        // 枚举费用
        // 来源位置与目标位置不同，不会重复使用线段
        // 因此费用正序、倒序均可
        for(int j=c;j<=B;j++)
        {
            // 来源状态必须可达，保证线段首尾相接
            if(dp[x][j-c]==-1)
                continue;

            dp[x+w][j]=max(dp[x+w][j],
                           dp[x][j-c]+f);
        }
    }

    // 必须恰好铺满L，但不要求恰好花完B
    int ans=-1;

    for(int j=0;j<=B;j++)
        ans=max(ans,dp[L][j]);

    cout<<ans<<'\n';

    return 0;
}