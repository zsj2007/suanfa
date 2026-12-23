#include<bits/stdc++.h>
using namespace std;

int n,t;
long long neg[205],pos[205];
double ans;

int main()
{
    cin>>n>>t;

    for(int i=0;i<n;i++)
    {
        int v,s;
        cin>>v>>s;

        int d=s-t;

        if(d==0)
            ans+=v;
        else if(d<0)
            neg[-d]+=1LL*v*(-d);
        else
            pos[d]+=1LL*v*d;
    }

    int i=1,j=1;

    while(i<=200 && j<=200)
    {
        if(neg[i]==0)
        {
            i++;
            continue;
        }

        if(pos[j]==0)
        {
            j++;
            continue;
        }

        // 可以互相抵消的偏差量
        long long x=min(neg[i],pos[j]);

        // 加入对应体积的低浓度和高浓度溶液
        ans+=1.0*x/i+1.0*x/j;

        neg[i]-=x;
        pos[j]-=x;
    }

    cout<<fixed<<setprecision(3)<<ans<<'\n';

    return 0;
}