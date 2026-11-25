//wrong

#include<bits/stdc++.h>
using namespace std;
#define M 200005
int t,n;
int type[M],co[M],dp[M];
int c_num=1;
int main()
{
    int flag=0;
ios::sync_with_stdio(0);
cin.tie(0);
cin>>t;
for(int i=0;i<t;i++)
{
    flag=0;
    c_num=1;
    co[1]=1;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>type[i];
    }
    
    
    for(int i=2;i<=n;i++)
    {
        if(type[i]==type[i-1])
        {
            
            co[i]=co[i-1];
        }
        else
        {
            if(c_num==1)
            {
                c_num=2;
                co[i]=2;
            }
            else
            {
               
                if(co[i-1]==1)
                co[i]=2;
                else
                co[i]=1;
            }
            if(i==n)
            flag=1;
        }
    }
    if(type[n]!=type[1])
    {
        if(co[n]==co[1])
        {
            if(flag==1)
            {c_num=3;
            co[n]=3;}
            else{
                if(co[1]==1)
                co[n]=2;
                else 
                co[n]=1;
            }

        }
    }
   
   cout<<c_num<<endl;
   for(int i=1;i<=n;i++)
   {
    cout<<co[i]<<" ";
   }
   cout<<endl;
}
return 0;
}