//反向的好处是，因为循环1->n;严格<没事，触发=，意味着一个前驱有两个相同价值的后继，这时候不用更新，自动保留更小的后继

#include<bits/stdc++.h>
using namespace std;
using ll =long long;
ll dp[25][15];
ll p[25][15];
ll t[15][15];
int n,m,T;
int nxt[25][15];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>T;
    while(T>0)
    {
        T--;
        memset(dp,0x3f,sizeof(dp));
        memset(nxt,0,sizeof(nxt));
        cin>>m>>n;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=m;j++)
            {
                cin>>p[j][i];
            }
        }
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=n;j++)
            {
                cin>>t[i][j];
            }
        }
        for(int i=1;i<=n;i++)
        {
            dp[m][i]=p[m][i];
        }
        for(int i=m-1;i>=1;i--)
        {
            for(int j=1;j<=n;j++)
            {
                for(int k=1;k<=n;k++)
                {
                if(dp[i][j]>dp[i+1][k]+t[j][k]+p[i][j])
                {
                    dp[i][j]=dp[i+1][k]+t[j][k]+p[i][j];
                    nxt[i][j]=k;
                }
            }
        }
        }
        ll temp=LLONG_MAX;
        int ans=0;
        for(int i=1;i<=n;i++)
        {
            if(dp[1][i]<temp)
            {
                temp=dp[1][i];
                ans=i;
            }
        }
        cout<<dp[1][ans]<<"\n";
         cout<<"Station"<<1<<":"<<' '<<"Line"<<ans<<"\n";

        for(int i=1;i<m;i++)
        {
            cout<<"Station"<<i+1<<":"<<' '<<"Line"<<nxt[i][ans]<<"\n";
            ans=nxt[i][ans];
        }
}
return 0;
}