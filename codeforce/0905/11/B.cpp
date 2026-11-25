/*#include <bits/stdc++.h>
using namespace std;


    ios::sync_with_stdio(false);
    cin.tie(nullptr);*/
#include <bits/stdc++.h>
using namespace std;
long long a,b,c,ans;

int main()
{


    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    for(int i=0;i<t;i++)
    {
        cin>>a>>b>>c;
        if(a>=b)
        ans=c+a-b;
        else
        {
            long long ans1,ans2;
            ans1=b-a;
            ans2=a+c-b;
            if(ans2<=0)
            {
                ans=ans1;
            }
            else
            {
                ans=max(ans1,ans2);
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}