/*==================================================
    最长回文子串：中心扩展法

    参数：
    s：原始字符串，0基下标

    返回值：
    任意一个最长回文子串

    使用条件：
    回文部分必须连续

    使用方法：
    string ans=longest_palindrome_substring(s);
    cout<<ans.size()<<'\n';
    cout<<ans<<'\n';

    时间复杂度：O(n^2)
    额外空间复杂度：O(1)
    不计返回字符串所占空间

    同时处理：
    奇数长度回文：aba
    偶数长度回文：abba
==================================================*/

string longest_palindrome_substring(const string& s)
{
    int n=s.size();

    int pos=0; // 最长回文子串起点
    int len=0; // 最长回文子串长度

    // 枚举回文中心
    for(int i=0;i<n;i++)
    {
        // type=0：奇数长度，以i为中心
        // type=1：偶数长度，以i和i+1之间为中心

        for(int type=0;type<=1;type++)
        {
            int l=i;
            int r=i+type;

            // 从中心向两侧扩展
            while(l>=0 && r<n && s[l]==s[r])
            {
                if(r-l+1>len)
                {
                    len=r-l+1;
                    pos=l;
                }

                l--;
                r++;
            }
        }
    }

    return s.substr(pos,len);
}