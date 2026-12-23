#include<bits/stdc++.h>
using namespace std;
#define M 2005
int f[M][M],g[M][M];
int t,n;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    while(t>0)
    {
        t--;
        string a,b;
        cin>>a>>b;
        int ans=0;
        a=" "+a;
        b=" "+b;
        for(int i=1;i<a.size();i++)
        {
            for(int j=1;j<b.size();j++)
            {
                if(a[i]==b[j])
                {
                    f[i][j]=f[i-1][j-1]+1;
                    g[i][j]=g[i-1][j-1]+1;
                }
                else{
                    f[i][j]=0;
                    g[i][j]=max(g[i-1][j],g[i][j-1]);
                    
                }
                ans=max(ans,f[i][j]);
            }
        }
        cout<<ans<<' '<<g[a.size()-1][b.size()-1]<<endl;
    }
    return 0;

}