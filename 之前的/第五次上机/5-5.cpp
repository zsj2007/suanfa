#include<bits/stdc++.h>
using namespace std;
struct work{
    int pre;
    int day;

};
struct cmpmax{
    bool operator()(const work&a,const work&b)const{
        return a.pre<b.pre;
    }
};
int main()
{
    int t;
    cin>>t;
    for(int i=0;i<t;i++)
    {

    long long ans=0;
        priority_queue<work,vector<work>,cmpmax>T;
        int n,k;
        cin>>n>>k;
        vector<work>p;
        for(int j=0;j<n;j++)
        {
            int num;
            cin>>num;
            p.push_back({num,j+1});
        }
        for(int j=0;j<=k-1;j++)
        {
            T.push(p[j]);
        }
        for(int j=k;j<=n+k-1;j++)
        {
            if(j<=n-1)
            {
                T.push(p[j]);
            }
            work tmp=T.top();
            T.pop();
            ans+=(long long)tmp.pre*(long long)(j+1-tmp.day);
        }
        cout<<ans<<endl;
    }
    return 0;
}