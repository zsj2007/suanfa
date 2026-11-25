#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int MOD=1e9+7;
int n,k;
vector<ll>w;
vector<int> k_state;
vector<int>id;
vector<ll> dp;
vector<ll> ndp;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k;
    w.resize(n+5);
    for(int i=1;i<=n;i++)
    {
        cin>>w[i];

    }
    int limit=1<<k;
    int full=limit-1;
    id.resize(limit+5);
    fill(id.begin(),id.end(),-1);
    for(int mask=0;mask<limit;mask++)
    {
        if((mask &(mask<<1))==0)
        {
            id[mask]=k_state.size();
            k_state.push_back(mask);
        }
    }
    int valid_state=k_state.size();
    dp.resize(valid_state);
ndp.resize(valid_state);
    fill(dp.begin(),dp.end(),0);
     fill(ndp.begin(),ndp.end(),0);
     for(int s=0;s<valid_state;s++)
     {
        int mask=k_state[s];
        ll val=1;
        for(int bit=0;bit<k;bit++)
        {
            if(mask&(1<<bit))
            {

                val=val*w[k-bit]%MOD;
            }
        }
        dp[s]=val;
     }
    vector<vector<int>> nxt(valid_state,vector<int>(2,-1));
    for(int s=0;s<valid_state;s++)
    {
        int mask=k_state[s];
        int m0=(mask<<1)&full;
        nxt[s][0]=id[m0];
        if((mask&1)==0&&(mask&1<<(k-1))==0)
        {
            int m1=((mask<<1)|1)&full;
            nxt[s][1]=id[m1];
        }
    }
for(int i=k+1;i<=n;i++)
{
    fill(ndp.begin(),ndp.end(),0);
    for(int s=0;s<valid_state;s++)
    {
        int to=nxt[s][0];

            ndp[to]=(ndp[to]+dp[s])%MOD;
            to=nxt[s][1];
            if(to!=-1)
            {
                ndp[to]=(  ndp[to]+dp[s]*w[i])%MOD;
            }
    }
    dp.swap(ndp);
}
ll ans=0;
    for(int s=0;s<valid_state;s++)
    {
        ans=(ans+dp[s])%MOD;
    }
    ans=(ans-1+MOD)%MOD;
    cout<<ans<<'\n';
    return 0;
}

