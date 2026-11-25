#include<bits/stdc++.h>
using namespace std;

int LIS(const vector<int>& a)
{
    vector<int> dp;

    for(int x:a)
    {
        auto it=lower_bound(dp.begin(),dp.end(),x);

        if(it==dp.end())
            dp.push_back(x);
        else
            *it=x;
    }

    return dp.size();
}
// 严格上升
auto it=lower_bound(dp.begin(),dp.end(),x);

// 单调不下降
auto it=upper_bound(dp.begin(),dp.end(),x);

// 严格下降
auto it=lower_bound(dp.begin(),dp.end(),x,greater<int>());

// 单调不上升
auto it=upper_bound(dp.begin(),dp.end(),x,greater<int>());