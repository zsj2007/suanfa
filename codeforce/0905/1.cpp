#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin>>n;
    int ans;
    for(int i=0;i<n;i++)
    {
        ans=0;
        int a,b;
    cin >> a >> b;

    string s;
    cin.ignore();

    getline(cin,s);
        int tmp=a/b;
        for(int j=0;j<tmp;j++)
        {
            int flag=0;
            for(int k=1;k<=b;k++)
            {
                if(s[j*b+k-1]=='0')
                {
                    flag=1;
                    break;
                }
            }
            if(flag==0)
            ans++;
        }
        cout<<ans<<endl;
        
    }
    return 0;
}