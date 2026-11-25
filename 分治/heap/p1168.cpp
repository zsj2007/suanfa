#include<iostream>
#include<vector>
#include<queue>
using namespace std;
using ll=long long;
int main()
{
    priority_queue<ll,vector<ll>,greater<ll>> dq_small;
    priority_queue<ll,vector<ll>,less<ll>> dq_large;
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        ll x;
        cin>>x;
        if(dq_large.empty()||x<=dq_large.top())
        {
            dq_large.push(x);
        }
    else
    {
        dq_small.push(x);
    }
    if(dq_large.size()>dq_small.size()+1)
    {
        dq_small.push(dq_large.top());
        dq_large.pop();
    }else if(dq_small.size()>dq_large.size())
    {
        dq_large.push(dq_small.top());
        dq_small.pop();
    }
    if(i&1==1)
    {
        cout<<dq_large.top()<<endl;

    }
    }
    return 0;
}
