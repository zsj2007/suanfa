#include<bits/stdc++.h>
using namespace std;
#define M 1000006
string s;
int biao[M];
int l,r,w;
bool is_even(int a)
{
    if((a&(1))==0)
    return true;
    else 
    return false;
}
int main()
{
    int n;
    cin>>n;
    cin>>s;
    if(!is_even(n))
    {
        cout<<"No"<<endl;
        return 0;
    }
    for(int i=0;i<s.length();i++)
    {
        if(s[i]=='L')
        l++;
        else if(s[i]=='R')
        r++;
        else
        {
            w++;
            biao[i]=1;
        }
    }
    if((w-abs(l-r)>=0)&&is_even(w-abs(l-r)))
    {
        cout<<"YES"<<endl;
        int m=n/2-l;
        for(int i=0;i<s.length();i++)
        {
            if(s[i]!='?')
            {
                cout<<s[i];
            }
            else
            {
                if(m>0)
                {
                    cout<<'L';
                    m--;
                }
                else
                {
                    cout<<'R';
                }
            }
        }

    }
    else
    cout<<"NO"<<endl;
    return 0;
}