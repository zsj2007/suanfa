#include<bits/stdc++.h>
using namespace std;
int n;
int numa[100005],numb[100005];
int numc[100005];
int ans[2005];
int cnt=0;
int jie[1000];

long long ans1;
int main()
{
    scanf("%d",&n);
    for(int i=0;i<n;i++)
    {
        scanf("%d",&numa[i]);

    }
    for(int i=0;i<n;i++)
    {
        scanf("%d",&numb[i]);
        
    }
    for(int i=0;i<n;i++)
    {
        numc[i]=numa[i]-numb[i];
        ans[numc[i]+1000]++;
    }
   
    for(int i=0;i<2005;i++)
    {
        if(ans[i]>=2)
        ans1+=1LL*ans[i]*(ans[i]-1)/2;}
        printf("%lld",ans1);
        return 0;

    }
    
