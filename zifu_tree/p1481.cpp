#include<bits/stdc++.h>
using namespace std;
unordered_map<unsigned long long,int>mp;


unsigned long long B = 131;
long long ans=0;
void hash_build(string s) {
    unsigned long long h[2005];   
    h[0] = 0;
    int dp=1;
    for (int i = 1; i <= (int)s.size(); i++) 
    {
        h[i] = h[i-1] * B + (s[i-1] - 'a' + 1);// 注意 +1, 不让字符变成 0
        if(mp.count(h[i]))
        {
            dp=max(dp,mp[h[i]]+1);
        }
        
    }
    mp[h[s.size()]]=dp;
    ans=max(ans,dp);
    
}

