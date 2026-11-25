#include <bits/stdc++.h>
using namespace std;
#define M 2005
int num[M],t,n;
int num1[M];
int max_idx,max_idx1;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>t;
   while(t>0)
   {
    t--;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
        if(num[i]==n)
        {
            max_idx=i;
        }
        else if(num[i]==n-1)
        {
            max_idx1=i;
        }
    }
    if(max_idx!=1&&max_idx!=n)
    {
        for(int i=1;i<=max_idx-1;i++)
        {
            for(int j=1;j<=n-max_idx;i++)
            {
                num1[j]=num[max_idx+j];
            }
            for(int j=n-max_idx+1;j<=n-j+1;i++)
            {
                num1[j]=num[];
            }
        }
    }
   }