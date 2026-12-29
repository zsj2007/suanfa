#include<bits/stdc++.h>
using namespace std;

using ll=long long;

const int M=100005;

ll a[M],dp[M];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;

    while(T--)
    {
        int n,k;
        cin>>n>>k;

        ll sum=0;

        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            sum+=a[i];
        }

        // 虚拟休息日
        dp[0]=0;
        a[n+1]=0;

        // 单调队列存储下标，dp值单调递增
        deque<int> q;
        q.push_back(0);

        for(int i=1;i<=n+1;i++)
        {
            // 删除超出合法转移范围的下标
            while(!q.empty() && q.front()<i-k-1)
                q.pop_front();

            // 第i天休息的最小累计损失
            dp[i]=dp[q.front()]+a[i];

            // 删除队尾不可能成为最优解的状态
            while(!q.empty() && dp[q.back()]>=dp[i])
                q.pop_back();

            q.push_back(i);
        }

        // 总收益减去最小休息损失
        cout<<sum-dp[n+1]<<'\n';
    }

    return 0;
}