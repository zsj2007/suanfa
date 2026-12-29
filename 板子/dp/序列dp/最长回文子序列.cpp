/*==================================================
    最长回文子序列

    参数：
    s：原始字符串，0基下标

    返回值：
    任意一个最长回文子序列

    使用条件：
    不要求连续，但必须保持原有相对顺序

    使用方法：
    string ans=longest_palindrome_subsequence(s);
    cout<<ans.size()<<'\n';
    cout<<ans<<'\n';

    时间复杂度：O(n^2)
    空间复杂度：O(n^2)

    不保证字典序最小
==================================================*/

string longest_palindrome_subsequence(const string& s)
{
    int n=s.size();

    if(n==0)
        return "";

    // dp[l][r]：
    // 区间[l,r]的最长回文子序列长度

    vector<vector<int>> dp(n,vector<int>(n,0));

    // 单个字符一定是回文
    for(int i=0;i<n;i++)
        dp[i][i]=1;

    // 枚举区间长度
    for(int len=2;len<=n;len++)
    {
        for(int l=0;l+len-1<n;l++)
        {
            int r=l+len-1;

            if(s[l]==s[r])
            {
                // len=2时，中间为空区间，代价为0
                dp[l][r]=dp[l+1][r-1]+2;
            }
            else
            {
                dp[l][r]=max(
                    dp[l+1][r],
                    dp[l][r-1]
                );
            }
        }
    }

    // 还原回文子序列
    string left,right;

    int l=0,r=n-1;

    while(l<=r)
    {
        // 回文中心只剩一个字符
        if(l==r)
        {
            left+=s[l];
            break;
        }

        // 两端相同，加入回文序列
        if(s[l]==s[r])
        {
            left+=s[l];
            right+=s[r];

            l++;
            r--;
        }

        // 两端不相同，舍弃其中一个
        else if(dp[l+1][r]>=dp[l][r-1])
        {
            l++;
        }
        else
        {
            r--;
        }
    }

    // 右半部分是从外向内加入的，需要反转
    reverse(right.begin(),right.end());

    return left+right;
}