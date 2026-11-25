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
        int tmp=0;
        int temp=0;
        int temp1=0;
        int temp2=0;
        ans.resize(len2);
        for(int i=0;i<len1;i++)
        {
            int a=(int)num1[i];
            int b=(int)num2[i];
            temp=a*b;
            temp+=tmp;
            temp1=temp%10;
            temp2=temp/10;
            tmp=temp2;
            ans[i]=(char)(temp1+'0');

           
        }
        for(int i=len1;i<len2;i++)
        {
            if(flag=1)
            {
                int a=(int)num1[i];
                temp=a+tmp;
                temp1=temp%10;
                temp2=temp/10;
                tmp=temp2;
                ans[i]=(char)(temp1+'0');
            }
            else
            {
                int a=(int)num2[i];
                temp=a+tmp;
                temp1=temp%10;
                temp2=temp/10;
                tmp=temp2;
                ans[i]=(char)(temp1+'0');
            }
        }
        if(tmp!=0)
        {
            ans.resize(len2+1);
            ans[len2]=(char)(tmp+'0');

        }
        
        cout<<ans<<endl;
    }
    return 0;
  
}



    