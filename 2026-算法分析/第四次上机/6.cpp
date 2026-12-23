#include<bits/stdc++.h>
using namespace std;
int n,m;
priority_queue<pair<long long,int>,vector<pair<long long,int>>,greater<pair<long long,int>>> qu;
vector<pair<long long,int>>work_time;
int ans[200005];
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=0;i<n;i++)
    {
        int a;
        cin>>a;
        work_time.push_back({a,i});
    }
    sort(work_time.begin(),work_time.end(),greater<pair<long long,int>>());
    for(int i=1;i<=m;i++)
    {
        qu.push({0,i});
    }
    for(int i=0;i<n;i++)
    {
        pair<long long,int> a=qu.top();
        qu.pop();
        ans[work_time[i].second]=a.second;
        qu.push({a.first+work_time[i].first,a.second});
    }
    for(int i=0;i<n;i++)
    {
        cout<<ans[i]<<' ';
    }
    cout<<endl;
    return 0;



}
