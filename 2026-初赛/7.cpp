#include<bits/stdc++.h>
using namespace std;

long long qpow(long long a,long long b)
{
    long long res=1;
    while(b--)
        res*=a;
    return res;
}
long long cal(long long l,long long r)
{
    if(r==l)
    {
        return r;
    }
    long long m=(l+r)/2;
    long long m1=m+1;
    long long b=1;
    while(1)
    {
         if(qpow(10,b)>m*m1)/*通分消浮点数*/
       {
        break;
       }
        else
        {
            b++;
        }
    }
    long long d1=qpow(10,b)/m1;
    d1++;
    cout<<'?'<<' '<<d1<<endl;
    long long a;
    cin>>a;
    if(a>=b+1)
    return cal(m1,r);
    else
    return cal(l,m);
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while (t>0)
    {
       t--;
       int n;
       cin>>n;
       long long l=qpow(10,n-1);
       long long r=qpow(10,n);
       r--;
    
       long long ans=cal(l,r);
       cout<<'!'<<' '<<ans<<endl;

    }
    return 0;
    
}