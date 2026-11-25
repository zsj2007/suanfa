#include<bits/stdc++.h>
using namespace std;
#define M 200005
int par[M],bia[M],dia[M];
int t,n;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    while(t>0)
    {
        t--;
        int flag=1;
        cin>>n;
        for(int i=1;i<=n;i++)
        {
            cin>>par[i];
        }
        for(int i=1;i<=n;i++)
        {
            int a;
            cin>>a;
            dia[a]=i-1;
        }
        for(int i=1;i<=n;i++)
        {
            
            bia[i]=dia[i]-dia[par[i]];
            if(bia[i]<0)
            {cout<<-1<<endl;
                flag=0;
                break;}
        }
        if(flag==1)
        {
            for(int i=1;i<=n;i++)
            {
                cout<<bia[i]<<' ';
            }
            cout<<endl;
        }

    }
    return 0;
}