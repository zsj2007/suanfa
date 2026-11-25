#include<bits/stdc++.h>
using namespace std;
#define M 10010 
int a[M],num[M],ma[M];
int n;
int main()
{
ios::sync_with_stdio(false);
cin.tie(0), cout.tie(0);
int ans1=0;
while(cin>>a[n])
{
    n++;
}
for(int i=n-1;i>=0;i--)
{
    num[i]=1;
}
for(int i=0;i<=n-1;i++)
{
    for(int j=0;j<i;j++)
    {
        if(a[j]>=a[i])
        {
            num[i]=max(num[i],num[j]+1);
            ans1=max(ans1,num[i]);
        }
    }
}
int ans2=1;
for(int i=0;i<n;i++)
{
    ma[num[i]]++;
    ans2=max(ans2,ma[num[i]]);
}
cout<<ans1<<' '<<ans2<<endl;}

