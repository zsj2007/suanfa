#include<bits/stdc++.h>
using namespace std;
string s1,s2;
# define M 10005

vector<int> prefix(const string s)
{
    vector<int>pi(s.size(),0);
    for(int i=1/*!*/;i<s.size();i++)
    {
        int j=pi[i-1];
        while (j>0&&s[i]!=s[j])
        {
            j=pi[j-1];
        }
        if(s[i]==s[j])
        {
            j++;
        }
        pi[i]=j;
        
    }
    return pi;
}
void kmp(string a,string b)
{
    vector<int>pi=prefix(b);
    int j=0;
    for(int i=0;i<a.size();i++)
    {
        
        while(j>0&&a[i]!=b[j])
        {
            j=pi[j-1];
        }/*!*/
        if(a[i]==b[j])
        {
            j++;
        }
        if(j==b.size())
        {
            int tmp=i-j+1;
            cout<<tmp<<endl;
            j=pi[j-1];/*!*/
        }
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>s1>>s2;
    prefix(s2);
    kmp(s1,s2);
    return 0;

}