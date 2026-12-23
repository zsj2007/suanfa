#include<bits/stdc++.h>
using namespace std;
priority_queue<int,vector<int>,greater<int>>T;
int main()
{
    int m;
    cin>>m;
    for(int i=0;i<m;i++)
    {
        int n;
        if(scanf("%d",&n)==1)
        {
            T.push(n);
        }
        else if(!T.empty())
        {
            int k=T.top();
            T.pop();
            cout<<k<<'\n';
            char a;
            scanf("%c",&a);
        }
    }
    return 0;
}