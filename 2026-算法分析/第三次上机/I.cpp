#include<bits/stdc++.h>
using namespace std;

#define ll long long

const int MOD=1e9+7;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,k;
    cin>>n>>k;

    vector<ll> w(n+1);

    for(int i=1;i<=n;i++)
    {
        cin>>w[i];
        w[i]%=MOD;
    }

    int limit=1<<k;
    int full=limit-1;

    // 1. 枚举前k位的所有合法状态
    vector<int> state;
    vector<int> id(limit,-1);

    for(int mask=0;mask<limit;mask++)
    {
        // 不能存在相邻两个1
        if((mask&(mask<<1))!=0)
            continue;

        id[mask]=state.size();
        state.push_back(mask);
    }

    int cnt=state.size();

    // 2. 初始化前k位的DP
    vector<ll> dp(cnt,0);
    vector<ll> ndp(cnt,0);

    for(int s=0;s<cnt;s++)
    {
        int mask=state[s];

        ll val=1;

        // 计算当前前缀的权值乘积
        for(int bit=0;bit<k;bit++)
        {
            if(mask&(1<<bit))
            {
                val=val*w[k-bit]%MOD;
            }
        }

        dp[s]=val;
    }

    // 3. 预处理每个状态的转移
    vector<vector<int>> nxt(cnt,vector<int>(2,-1));

    for(int s=0;s<cnt;s++)
    {
        int mask=state[s];

        // 当前位染白
        int m0=(mask<<1)&full;

        nxt[s][0]=id[m0];

        // 当前位染黑
        if((mask&1)==0 &&
           (mask&(1<<(k-1)))==0)
        {
            int m1=((mask<<1)|1)&full;

            nxt[s][1]=id[m1];
        }
    }

    // 4. 从第k+1位开始DP
    for(int i=k+1;i<=n;i++)
    {
        fill(ndp.begin(),ndp.end(),0);

        for(int s=0;s<cnt;s++)
        {
            // 染白：贡献不变
            int to=nxt[s][0];

            ndp[to]=(ndp[to]+dp[s])%MOD;

            // 染黑：贡献乘上w[i]
            to=nxt[s][1];

            if(to!=-1)
            {
                ndp[to]=(
                    ndp[to]+dp[s]*w[i]
                )%MOD;
            }
        }

        dp.swap(ndp);
    }

    // 5. 统计所有方案的贡献
    ll ans=0;

    for(int s=0;s<cnt;s++)
    {
        ans=(ans+dp[s])%MOD;
    }

    // 排除全白方案
    ans=(ans-1+MOD)%MOD;

    cout<<ans<<'\n';

    return 0;
}