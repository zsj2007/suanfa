#include <bits/stdc++.h>
using namespace std;

// 奇回文
vector<int> Manacher_ji(string s)
{
    int len=s.size();
    vector<int>temp(len,0);

    int l=0,r=-1;//截至目前，所有已经计算过的回文中心中，右端点最靠右的那个回文区间 [l,r]

    for(int i=0;i<len;i++)
    {
        int k=1;

        if(i<=r)
        {
            int limit=r-i+1;
            int j=l+r-i;//对称位置

            k=min(limit,temp[j]);//继承对称位置，但不能大于限制
        }

        while(i-k>=0&&i+k<len&&s[i-k]==s[i+k])
        {
            k++;
        }

        temp[i]=k;

        if(i+k-1>r)
        {
            r=i+k-1;
            l=i-k+1;
        }
    }

    return temp;
}

// 偶回文
vector<int> Manacher_ou(string s)
{
    int len=s.size();
    vector<int>temp(len,0);

    int l=0,r=-1;

    for(int i=0;i<len;i++)
    {
        int k=0;

        if(i<=r)
        {
            int limit=r-i+1;
            int j=l+r-i+1;

            k=min(limit,temp[j]);
        }

        while(i-k-1>=0&&i+k<len&&s[i-k-1]==s[i+k])
        {
            k++;
        }

        temp[i]=k;

        if(i+k-1>r)
        {
            r=i+k-1;
            l=i-k;
        }
    }

    return temp;
}

int main()
{
    string s;
    cin>>s;

    vector<int>d1=Manacher_ji(s);
    vector<int>d2=Manacher_ou(s);

    int ans=0;

    for(int i=0;i<(int)s.size();i++)
    {
        ans=max(ans,2*d1[i]-1);
        ans=max(ans,2*d2[i]);
    }

    cout<<ans<<"\n";

    return 0;
}