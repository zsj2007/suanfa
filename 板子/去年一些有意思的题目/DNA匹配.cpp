#include<bits/stdc++.h>
using namespace std;

/*
    DNA分子比对：LCS / 编辑距离的变式

    得分规则：
    相同字符匹配：+1
    不同字符匹配：0
    字符与空白匹配：-2

    状态定义：
    dp[i][j]：a的前i个字符与b的前j个字符
              进行比对能够获得的最大分数。

    三种转移：
    dp[i-1][j-1]+(a[i]==b[j])  两个字符直接匹配
    dp[i-1][j]-2               b插入空白
    dp[i][j-1]-2               a插入空白

    初始化：
    dp[i][0]=-2*i
    dp[0][j]=-2*j
    因为一个序列为空时，另一个序列只能与空白匹配。

    时间复杂度：O(nm)
    空间复杂度：O(nm)
*/

const int M=1005;
int dp[M][M];

int DNA(string a,string b)
{
    int n=a.size(),m=b.size();

    a=" "+a;
    b=" "+b;

    // 初始化边界
    for(int i=0;i<=n;i++)
        dp[i][0]=-2*i;

    for(int j=0;j<=m;j++)
        dp[0][j]=-2*j;

    // 枚举两个序列的处理进度
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            dp[i][j]=max({
                dp[i-1][j-1]+(a[i]==b[j]), // 直接匹配
                dp[i-1][j]-2,             // b插入空白
                dp[i][j-1]-2              // a插入空白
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

    cout<<DNA(a,b)<<'\n';

    return 0;
}