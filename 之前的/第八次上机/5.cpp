#include <bits/stdc++.h>
using namespace std;
int n,m;
vector<int>num;
int main()
{
    cin>>n>>m;
    for(int i=0;i<n;i++)
    {
        num.push_back(i+1);}
    for(int i=1;i<=m;i++)
    {
        int a,b;
        cin>>a>>b;
        vector<int>tmp;
        for(int j=a-1;j<a+b-1;j++)
        {
            tmp.push_back(num[j]);//细节
        }
        for(int j=0;j<b;j++)
        {
            num.erase(num.begin()+a-1);
        }
        num.insert(num.begin(),tmp.begin(),tmp.end());//细节


        
    }
    for(int i=0;i<n;i++)
    {
        cout<<num[i]<<" ";
    }
    return 0;
}