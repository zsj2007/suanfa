#include<iostream>
#include<vector>
#define N 998244353
using namespace std;
int n;
using ll=long long;
ll jie[1000005];
void jiecheng(int x)
{
    
    jie[0]=1;
    for(int i=1;i<=x;i++)
    {
       jie[i]=(jie[i-1]*i)%N;
    }
   
}
ll qpow(ll a,ll b)
{
    ll ans=1;
    while(b)
    {
        if(b&1)ans=ans*a%N;
        a=a*a%N;
        b>>=1;
    }
    return ans;
}
ll inv(ll a)
{
    return qpow(a,N-2);
}
int main()
{
    ios::sync_with_stdio(false);
cin.tie(0);

    cin>>n;
    ll ans=0;
    ll inv2 = inv(2); // 提前算好
    jiecheng(n);
    for(int i=1;i<=n;i++)
    {
        ans=(i*ans%N+(((jie[i]*(i-1))%N)*(inv2%N)%N))%N;
        ans=(ans%N+N)%N;

    }
    cout<<ans<<endl;
    return 0;
}

