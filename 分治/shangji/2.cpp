#include<bits/stdc++.h>
using namespace std;
string s;
string tmp;
long long cnt;
int main()
{
    while(getline(cin,s))
    {
        for(int i=0;i<s.length();i++)
        {
            if(s[i]==' ')
            {
                if(tmp=="happy")
                cnt++;
                tmp="\0";
            }
            else
            {
                tmp.push_back(s[i]);
            }
            if(i==s.length()-1)
            {
                if(tmp=="happy")
                cnt++;
                tmp="\0";
            }
        }
    }
    cout<<cnt<<endl;
    return 0;
}