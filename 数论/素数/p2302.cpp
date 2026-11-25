# include <bits/stdc++.h>
using namespace std;

long long gcd(long long x,long long y)
{
    if(y==0)
    return x;
    return gcd(y,x%y);
}
int main()
{
    long long n;
    cin>>n;
    long long ans=0;
    for(int i=0;i<n;i++)
    {
         ans+=gcd(i+1,n);
       
    }
    cout<<ans<<endl;
    return 0;
}
