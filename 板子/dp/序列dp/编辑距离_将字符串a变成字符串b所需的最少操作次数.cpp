#include<bits/stdc++.h>
using namespace std;

/*
    编辑距离：
    将字符串a变成字符串b所需的最少操作次数。

    允许三种操作，每次代价为1：
    1. 删除一个字符
    2. 插入一个字符
    3. 替换一个字符

    dp[i][j]：
    将a的前i个字符变成b的前j个字符的最小代价。

    状态转移：
    dp[i-1][j]+1                 删除
    dp[i][j-1]+1                 插入
    dp[i-1][j-1]+(a[i]!=b[j])     替换或直接匹配

    初始化：
    dp[i][0]=i   删除所有字符
    dp[0][j]=j   插入所有字符

    时间复杂度：O(nm)
    空间复杂度：O(nm)
*/

const int M=1005;
int dp[M][M];

int edit_distance(string a,string b)
{
    int n=a.size(),m=b.size();

    a=" "+a;
    b=" "+b;

    for(int i=0;i<=n;i++)
        dp[i][0]=i;

    for(int j=0;j<=m;j++)
        dp[0][j]=j;

    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            dp[i][j]=min({
                dp[i-1][j]+1,             // 删除
                dp[i][j-1]+1,             // 插入
                dp[i-1][j-1]+(a[i]!=b[j]) // 替换或匹配
            });
        }
    }

    return dp[n][m];
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a,b;
    cin>>a>>b;

    cout<<edit_distance(a,b)<<'\n';

    return 0;
}