#include<bits/stdc++.h>
using namespace std;
#define M 50
long long p[M][M],t[M][M],ans,dp[M][M];
int T,m,n;
int reward[M][M];
int xu[M];
vector<vector<string>> pre_char{M,vector<string>{M,""}};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>T;
    while(T>0)
    {
        T--;
    memset(dp,0x3f,sizeof(dp));
    ans=0;
    cin>>m>>n;
    
    
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<m;j++)
        {
            cin>>p[i][j];
        }
    }
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cin>>t[i][j];
        }
    }
   
    
    for(int i=0;i<n;i++)
    {
        
            dp[0][i]=p[i][0];
            pre_char[0][i]=char(i+1);
            
            
           
        
    }
    for(int i=1;i<m;i++)
    {
        for(int j=0;j<n;j++)
        {
            for(int k=0;k<n;k++)
            {
            long long temp=dp[i-1][k]+t[k][j]+p[j][i];
            string temp_pre_char=pre_char[i-1][k]+char(j+1);
            
            if(dp[i][j]>temp)
            {
                dp[i][j]=temp;
                reward[i][j]=k+1;
                pre_char[i][j]=temp_pre_char;
            }
            else if(dp[i][j]==temp&&pre_char[i][j]>temp_pre_char)
            {
                reward[i][j]=k+1;
                pre_char[i][j]=temp_pre_char;
            }
           
            
        }
    }
    }
   ans=LLONG_MAX;
    string ans1="";
    int tt;
    for(int k=0;k<n;k++)
    {
       if(ans>dp[m-1][k])
       {
        ans=dp[m-1][k];
        ans1=pre_char[m-1][k];
        tt=k+1;
       }
       else if(ans==dp[m-1][k]&&pre_char[m-1][k]<ans1)
       {
        tt=k+1;
        ans1=pre_char[m-1][k];
       }
        
    }
     xu[m]=tt;
    for(int i=m-1;i>=1;i--)
    {
       xu[i]=reward[i][xu[i+1]-1];
    }
    cout<<ans<<endl;
    for(int i=1;i<=m;i++)
    {
        cout<<"Station"<<i<<": Line"<<xu[i]<<endl;
    }
   
}
    return 0;
}