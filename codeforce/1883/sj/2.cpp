#include <bits/stdc++.h>
using namespace std;
string num1,num2,ans;
int t;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
    cin.ignore();
    while(t>0)
    {
        t--;
        int flag=0;
        getline(cin,num1);
        getline(cin,num2);
        int len1=min(num1.length(),num2.length());
        int len2=max(num1.length(),num2.length());
        if(num1.length()>num2.length())
        {
            flag=1;
        }

        if(flag==1)
            swap(num1,num2);
        reverse(num1.begin(),num1.end());
        reverse(num2.begin(),num2.end());
        int tmp=0;
        int temp=0;
        int temp1=0;
        int temp2=0;
        ans.assign(len1+len2,'0');
        for(int i=0;i<len1;i++)
        {
            tmp=0;

            for(int j=0;j<len2;j++)
            {
                int a=num1[i]-'0';
                int b=num2[j]-'0';
                temp=a*b+(ans[i+j]-'0')+tmp;
                temp1=temp%10;
                temp2=temp/10;
                tmp=temp2;
                ans[i+j]=(char)(temp1+'0');
            }
            ans[i+len2]=(char)(tmp+'0');
        }
        while(ans.length()>1&&ans.back()=='0')
        {
            ans.pop_back();
        }
        reverse(ans.begin(),ans.end());
        cout<<ans<<endl;
    }
    return 0;
}