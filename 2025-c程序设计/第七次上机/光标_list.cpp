#include<iostream>
#include<list>
#include<algorithm>
#include<vector>
using namespace std;
int main()
{
    string s;
    cin>>s;
    string s1;
    cin>>s1;
    list<char>v;
    list<char>::iterator it=v.begin();
   v.insert(it,s[0]);
    for(int i=1;i<s.size();i++)
    { 
    if(s1[i-1]=='L')
{
    it--;
    v.insert(it,s[i]);
}
if(s1[i-1]=='R')
    {
    v.insert(it,s[i]);
    }
    }
for(it=v.begin();it!=v.end();it++)
{
    cout<<*it;
}
return 0;
}

