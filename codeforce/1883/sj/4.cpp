#include <bits/stdc++.h>
using namespace std;
int nextRand()
{
    static unsigned int seed = 0x13579BDFu;

    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed % 100001;
}
int t,n;
long long ans;
vector<int>num;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    while(t>0)
    {
        t--;
        cin>>n;
        num.resize(n);
        ans=0;
        for(int i=0;i<n;i++)
        {
            num[i]=nextRand();
        }
   
    sort(num.begin(),num.end());
    for(int i=0;i<n;i++)
    {
        ans+=1LL*num[i]*(i+1);
    }
    cout<<ans<<endl;



    }
    return 0;
}
