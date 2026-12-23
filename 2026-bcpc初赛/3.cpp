#include<bits/stdc++.h>
using namespace std;
#define M 100005
#define INF 1000000007
struct NL{
    long long val;
    long long num;
    bool operator <(const NL& x)const{
        return val<x.val;
    }
};
priority_queue<NL> qu;


int n,x,y;
long long ans;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>x>>y;
    for(int i=0;i<n;i++)
    {
        NL nl;
        cin>>nl.val>>nl.num;
        qu.push(nl);
    }

    long long yu=1LL*x*y;
    while(!qu.empty()&&yu>0)
    {
        NL cur=qu.top();
        qu.pop();
        long long k=min({cur.num, 1LL*x,yu});
        ans=(ans+k*cur.val%INF+INF)%INF;
        yu-=k;
    }
    cout<<ans<<endl;
    return 0;
}