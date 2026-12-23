#include<bits/stdc++.h>
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    list<char>l;
    string w;
    string p;
    cin>>w;
    cin>>p;
     auto it=l.begin();
    for(int i=0;i<w.size();i++)
    {
       it=l.insert(it,w[i]);
       if(p[i]=='R')
       it++;
    
        
    }
    for(auto it=l.begin();it!=l.end();it++)
    {
        cout<<*it;
    }
    cout<<endl;
    return 0;
}