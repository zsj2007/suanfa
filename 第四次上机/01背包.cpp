#include<bits/stdc++.h>
using namespace std;
#define M 10000
long long ans[M];
int n,m;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    long long ans1=0;
    for(int i=0;i<n;i++)
    {
        int w,v;
        cin>>w>>v;
        int vo=m;
        while(vo>=0)
        {
            if(vo>=w)
            {
                ans[vo]=max(ans[vo-w]+1LL*v,ans[vo]);
                ans1=max(ans1,ans[vo]);
            }
            vo--;
        }
    }
    cout<<ans1<<endl;
    return 0;
}