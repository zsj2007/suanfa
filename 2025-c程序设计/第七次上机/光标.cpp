#include<iostream>
#include<string>
#include<algorithm>
#include<vector>

using namespace std;
int main()
{    string s;
    cin>>s;
    string s1;
    cin>>s1;
    vector<char>v;
    int idx=0;
    v.push_back(s[0]);
    for(int i=1;i<s.size();i++)
    {
        idx++;
    if(s1[i-1]=='L')
{
    idx--;
    v.insert(v.begin()+idx,s[i]);
}
if(s1[i-1]=='R')
    {
    v.insert(v.begin()+idx,s[i]);
    }
    }

for(int i=0;i<v.size();i++)
{
    cout<<v[i];
}
return 0;
}