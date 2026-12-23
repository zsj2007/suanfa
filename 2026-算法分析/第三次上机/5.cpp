#include<bits/stdc++.h>
using namespace std;
int T,n;
long long num[100005];
int main()
{
    cin>>T;
    while(T>0)
    {
        T--;
        cin>>n;
        priority_queue<long long,vector<long long>,greater<long long>>dq;
        for(int i=1;i<=n;i++)
        {
            long long a;
            cin>>a;
            dq.push(a);
        }
        long long ans=0;
       
        while(dq.size()>1)
        {
            long long a=dq.top();
            dq.pop();
            long long b=dq.top();
            dq.pop();
            long long tmp=a+b;
            ans+=tmp;
            
            dq.push(tmp);
            
            
        }
        cout<<ans<<endl;

    }
    return 0;
}
