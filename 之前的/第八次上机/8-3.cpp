#include<bits/stdc++.h>
using namespace std;
vector<string>k;
void my_swap(string &s,string &q)
{
    string tmp=q;
    q=s;
    s=tmp;
}
int main()
{
    int n,m;
    cin>>n>>m;
    for(int i=0;i<n;i++)
    {
        int kk;
        cin>>kk;
    }
    for(int i=0;i<n;i++)
    {
        string s;
        cin>>s;
        k.push_back(s);
    }
    for(int i=0;i<m;i++)
    {
        int a,b;
        cin>>a>>b;
        my_swap(k[a-1],k[b-1]);
    }
    for(int i=0;i<n;i++)
    {
        cout<<k[i]<<'\n';
    }
    return 0;
}