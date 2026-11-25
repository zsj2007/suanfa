#include <bits/stdc++.h>
using namespace std;
bool jishu(long long i)
{
    int ans=i-(i>>1)*2;
    if(ans==1)
    return true;
    else
    return false;
}
int ji,ou1,ou2,ans;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        int num;
        cin>>num;
        ji=0,ou1=0,ou2=0;
        for(int j=1;j<=num;j++)
        {
            long long temp;
            cin>>temp;
            if(jishu(temp))
            {
                ji++;
            }
            else{
                long long tmp=temp/2;
                if(jishu(tmp))
                ou1++;
                else
                ou2++;
            }
        }
        ans=max({ji,ou1,ou2});
        cout<<ans<<endl;
        
    }
    return 0;}
    