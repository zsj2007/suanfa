#include<bits/stdc++.h>
using namespace std;
#define M 200005
int n;
int pos[M],y[M];


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t>0)
    {
        t--;
        cin>>n;
        vector<pair<int,int>> tmp;
vector<int>dp;
        for(int i=0;i<n;i++)
        {
            int a,b;
            cin>>a>>b;
            pos[i]=a;
            y[i]=b-a;
            if(y[i]>=0)
            {
                tmp.push_back({pos[i],y[i]});
            }
        }
        sort(tmp.begin(),tmp.end());
        for(pair<int,int> a:tmp)
        {
            auto it=upper_bound(dp.begin(),dp.end(),a.second);
            if(it==dp.end())
            {
                dp.push_back(a.second);
            }
            else
            {
                *it=a.second;
            }
        }
        cout<<dp.size()<<endl;
    }
    return 0;
}