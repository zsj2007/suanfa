#include<bits/stdc++.h>
using namespace std;

using ll=long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; // 叶节点数量
    cin>>n;

    // 小根堆，维护当前所有待合并的节点权值
    priority_queue<ll,vector<ll>,greater<ll>> qu;

    for(int i=0;i<n;i++)
    {
        ll x; // 叶节点权值
        cin>>x;
        qu.push(x);
    }

    ll ans=0; // 最小带权路径长度WPL

    // 每次合并权值最小的两个节点
    while(qu.size()>1)
    {
        ll a=qu.top();
        qu.pop();

        ll b=qu.top();
        qu.pop();

        ll c=a+b; // 新父节点的权值

        ans+=c;   // 累加本次合并代价
        qu.push(c);
    }

    cout<<ans<<'\n';

    return 0;
}