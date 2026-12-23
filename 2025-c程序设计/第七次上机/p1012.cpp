#include <iostream>
#include <vector>
#include<algorithm>
#include<numeric>
#include<string>
using namespace std;
bool cmp(string a,string b)
{
    return a+b>b+a;
}
int main()
{
vector<string>v;
int n;
cin>>n;
for(int i=1;i<=n;i++)
{
    string s;
    cin>>s;
    v.push_back(s); 

}
sort(v.begin(),v.end(),cmp);
string ans=accumulate(v.begin(),v.end(),string("\0"));
cout<<ans<<endl;
return 0;
}