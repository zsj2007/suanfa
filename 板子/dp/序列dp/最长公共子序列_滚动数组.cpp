/*==================================================
    滚动数组求LCS长度

    参数：
    a、b：两个原始字符串

    返回值：
    最长公共子序列长度

    使用方法：
    cout<<lcs_length(a,b);

    使用条件：
    只需要长度，不需要直接还原具体方案

    时间复杂度：O(nm)
    空间复杂度：O(min(n,m))
==================================================*/

int lcs_length(const string& a,const string& b)
{
    // 保证b是较短的字符串，以节省空间
    if(a.size()<b.size())
        return lcs_length(b,a);

    int n=a.size(),m=b.size();

    vector<int> dp(m+1,0);

    for(int i=1;i<=n;i++)
    {
        int last=0; // 上一行的左上角状态

        for(int j=1;j<=m;j++)
        {
            int tmp=dp[j]; // 更新前的上方状态

            if(a[i-1]==b[j-1])
                dp[j]=last+1;
            else
                dp[j]=max(dp[j],dp[j-1]);

            last=tmp;
        }
    }

    return dp[m];
}