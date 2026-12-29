#include<bits/stdc++.h>
using namespace std;

/*
    编辑距离 + 路径还原

    dp[i][j]：
    将a的前i个字符变成b的前j个字符的最少操作次数。

    操作类型：
    M：匹配，不需要编辑
    R：替换
    D：删除
    I：插入

    还原方法：
    1. 从dp[n][m]反向寻找状态来源
    2. 记录每一步操作
    3. reverse得到正向操作顺序
    4. 维护当前字符串中的编辑位置pos

    输出的位置从1开始，表示执行当前操作时的位置。
    存在多种最优方案时，输出其中一种。

    时间复杂度：O(nm)
    空间复杂度：O(nm)
*/

const int M=1005;
int dp[M][M];

struct Op
{
    char type; // 操作类型
    char ch;   // 插入或替换的目标字符
};

void edit_distance(string a,string b)
{
    int n=a.size(),m=b.size();

    a=" "+a;
    b=" "+b;

    // ==================== 计算编辑距离 ====================

    for(int i=0;i<=n;i++)
        dp[i][0]=i;

    for(int j=0;j<=m;j++)
        dp[0][j]=j;

    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=m;j++)
        {
            dp[i][j]=min({
                dp[i-1][j]+1,
                dp[i][j-1]+1,
                dp[i-1][j-1]+(a[i]!=b[j])
            });
        }
    }

    cout<<dp[n][m]<<'\n';

    // ==================== 反向还原路径 ====================

    vector<Op> ops;

    int i=n,j=m;

    while(i>0 || j>0)
    {
        // 匹配或替换
        if(i>0 && j>0 &&
           dp[i][j]==dp[i-1][j-1]+(a[i]!=b[j]))
        {
            if(a[i]==b[j])
                ops.push_back({'M',b[j]});
            else
                ops.push_back({'R',b[j]});

            i--;
            j--;
        }

        // 删除a中的字符
        else if(i>0 && dp[i][j]==dp[i-1][j]+1)
        {
            ops.push_back({'D',a[i]});
            i--;
        }

        // 插入b中的字符
        else
        {
            ops.push_back({'I',b[j]});
            j--;
        }
    }

    // 反向记录的操作需要翻转
    reverse(ops.begin(),ops.end());

    // ==================== 正向输出操作 ====================

    int pos=1;

    for(Op op:ops)
    {
        if(op.type=='M')
        {
            // 字符已经相同，直接向后移动
            pos++;
        }
        else if(op.type=='R')
        {
            cout<<"Replace "<<pos<<" "<<op.ch<<'\n';
            pos++;
        }
        else if(op.type=='D')
        {
            cout<<"Delete "<<pos<<'\n';

            // 删除后，后面的字符向前移动
            // 因此pos不变
        }
        else if(op.type=='I')
        {
            cout<<"Insert "<<pos<<" "<<op.ch<<'\n';

            // 插入后，继续处理下一个位置
            pos++;
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a,b;
    cin>>a>>b;

    edit_distance(a,b);

    return 0;
}