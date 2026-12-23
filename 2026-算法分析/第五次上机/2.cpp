#include<bits/stdc++.h>
using namespace std;
#define M 100005
int t,n,m;
int a;
int b;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    while(t>0)
    {
        t--;
        cin>>n>>m;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=m;j++)
            {
                int temp;
                cin>>temp;
                if(i==1&&j==1)
                {
                    a=temp;
                }
                if(i==n&&j==m)
                {
                    b=temp;
                }
            }
        }
        int ans=abs(a-b);
        cout<<ans<<endl;
    }
    return 0;
}