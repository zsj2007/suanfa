#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int N=10005;
const ll INF=LLONG_MAX/4;

int n;       // 钢条总长度
ll p[N];     // p[i]：长度为i的钢条售价
ll dp[N];    // dp[i]：长度为i的钢条的最大收益
int pre[N];  // pre[i]：长度为i时，最优切下的第一段长度

/*==================================================
    钢条切割

    使用条件：
    1. 钢条必须全部出售，不允许浪费
    2. 切割不产生损耗和额外费用
    3. 相同长度的钢条可以重复选择
    4. 所有长度1~n均有对应售价
    5. 0<=n<N，收益不超过long long及INF范围

    使用方法：
    读入n和p[1]~p[n]
    调用cut_rod()
    dp[n]即为最大收益

    时间复杂度：O(n^2)
    空间复杂度：O(n)
==================================================*/

void cut_rod()
{
    dp[0]=0;

    // 枚举钢条总长度
    for(int i=1;i<=n;i++)
    {
        dp[i]=-INF;

        // 枚举切下的第一段长度
        for(int j=1;j<=i;j++)
        {
            ll temp=p[j]+dp[i-j];

            if(temp>dp[i])
            {
                dp[i]=temp;
                pre[i]=j;
            }
        }
    }
}


/*==================================================
    还原最优切割方案

    参数len：待还原的钢条长度
    使用条件：必须先调用cut_rod()

    使用方法：
    print(n);

    输出的是每一段的长度，而不是切割位置
    时间复杂度：O(n)

    j从小到大枚举，相同收益不更新，
    得到段长序列字典序最小的最优方案。
==================================================*/

void print(int len)
{
    while(len>0)
    {
        cout<<pre[len]<<' ';
        len-=pre[len];
    }
    cout<<'\n';
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n;

    for(int i=1;i<=n;i++)
        cin>>p[i];

    cut_rod();

    cout<<dp[n]<<'\n';

    print(n);

    return 0;
}