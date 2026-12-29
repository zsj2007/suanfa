/*==================================================
    最长公共子串

    参数：
    a、b：两个原始字符串

    返回值：
    任意一个最长公共子串
    ans.size()即最长公共子串长度

    使用条件：
    公共部分必须连续

    使用方法：
    string ans=longest_common_substring(a,b);
    cout<<ans.size()<<'\n';
    cout<<ans<<'\n';

    时间复杂度：O(nm)
    空间复杂度：O(min(n,m))

    不保证字典序最小
==================================================*/

string longest_common_substring(
    const string& a,const string& b)
{
    // 保证较短字符串作为dp的第二维
    if(a.size()<b.size())
        return longest_common_substring(b,a);

    int n=a.size(),m=b.size();

    // dp[j]：
    // 以a当前字符和b[j-1]结尾的最长公共子串长度

    vector<int> dp(m+1,0);

    int ans=0; // 最长公共子串长度
    int pos=0; // 最长公共子串在a中的结束下标

    for(int i=1;i<=n;i++)
    {
        // 倒序遍历，保留上一行的左上角状态
        for(int j=m;j>=1;j--)
        {
            if(a[i-1]==b[j-1])
                dp[j]=dp[j-1]+1;
            else
                dp[j]=0; // 不相等，连续性断开

            if(dp[j]>ans)
            {
                ans=dp[j];
                pos=i-1;
            }
        }
    }

    if(ans==0)
        return "";

    // substr(起始下标,长度)
    return a.substr(pos-ans+1,ans);
}