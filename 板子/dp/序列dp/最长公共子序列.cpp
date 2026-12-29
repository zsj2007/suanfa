#include<bits/stdc++.h>
using namespace std;

/*==================================================
    最长公共子序列 LCS

    参数：
    a、b：两个原始字符串，0基下标

    返回值：
    任意一个最长公共子序列
    返回字符串的size()就是LCS长度

    使用条件：
    保持原有相对顺序，但不要求连续

    使用方法：
    string ans=lcs(a,b);
    cout<<ans.size()<<'\n';
    cout<<ans<<'\n';

    时间复杂度：O(nm)
    空间复杂度：O(nm)

    不保证字典序最小
==================================================*/

string lcs(const string& a,const string& b)
{
    int n=a.size(),m=b.size();

    // dp[i][j]：
    // a前i个字符与b前j个字符的LCS长度

    vector<vector<int>> dp(n+1,vector<int>(m+1,0));

    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            if(a[i-1]==b[j-1])
                dp[i][j]=dp[i-1][j-1]+1;
            else
                dp[i][j]=max(dp[i-1][j],dp[i][j-1]);
        }
    }

    // 不需要额外的pre数组，直接根据dp回溯
    string ans;

    int i=n,j=m;

    while(i>0 && j>0)
    {
        if(a[i-1]==b[j-1])
        {
            ans+=a[i-1];
            i--;
            j--;
        }
        else if(dp[i-1][j]>=dp[i][j-1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }

    reverse(ans.begin(),ans.end());

    return ans;
}