#include<bits/stdc++.h>
using namespace std;
string s1,s2;
vector<char>s3;
stack<char>s;
int main()
{
    cin>>s1;
    s2.resize(s1.size());  
    s2[s1.size()-1]=s1[s1.size()-1];
    for(int i=s1.size()-2;i>0;i--)
    {
        if(s1[i]<s2[i+1])
        s2[i]=s1[i];
        else
        {
            s2[i]=s2[i+1];
        }

    }
    for(int j=0;j<s1.size();j++)
    {
        
        while(!s.empty()&&s.top()<=s2[j])
        {
            s3.push_back(s.top());
            s.pop();
        }
    s.push(s1[j]);
    }
        while(!s.empty())
        {
            s3.push_back(s.top());
            s.pop();
        }
        for(int w=0;w<s3.size();w++)
        {
            cout<<s3[w];
        }
        return 0;

    


}