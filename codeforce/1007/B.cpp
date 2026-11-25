#include <bits/stdc++.h>
using namespace std;
#define M 200005
int print[M];
int t;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    for(int k=0;k<t;k++)
    {
        int n;
        string s;
        stack<int> st;
        cin>>n;
        memset(print,0,(n+5)*sizeof(int));
       
        getline(cin>>ws,s);
        int delta=0;
        for(int i=0;i<s.length();i++)
        {
            if(s[i]=='1')
            {
                st.push(i+1);
            }
            else if(s[i]=='2')
            {
                if(!st.empty())
                {
                    print[st.top()]=1;
                    st.pop();
                    delta++;
                }
                else
                {
                    print[i+1]=1;
                    delta++;
                }
            }
            else{
                print[i+1]=1;
                delta++;
            }
        }
        int ans=n-delta;
        cout<<ans<<endl;
        for(int i=1;i<=n;i++)
        {
            if(print[i]==0)
            cout<<i<<' ';
        }
        cout<<endl;
    }
    return 0;
}