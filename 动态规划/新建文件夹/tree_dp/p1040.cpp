#include<bits/stdc++.h>
using namespace std;

#define M 32
#define ll long long
ll dp[M][M];
ll root[M][M];
ll num[M];
void p(int a,int b)
{
    printf("%lld ",root[a][b]);
    if(root[a][b]>a)
    p(a,root[a][b]-1);
    if(root[a][b]<b)
    p(root[a][b]+1,b);
}
int main()
{
    int n;
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        cin>>num[i];
    }
    
    for(int length=1;length<=n;length++)
    {
        for(int i=1;i<=n-length+1;i++)
        {
            int temp=0;
            for(int k=i;k<=i+length-1;k++)
            {
                
                if(k==i)
                {
                    dp[i][i+length-1]=max(dp[i][i+length-1],num[i]+dp[i+1][i+length-1]/*zhi0*/);
                    if(dp[i][i+length-1]==(num[i]+dp[i+1][i+length-1]))
                    temp=k;
                }
                else if(k==i+length-1)
                {dp[i][i+length-1]=max(dp[i][i+length-1],num[i+length-1]+dp[i][i+length-1-1]/*zhi0*/);
                    if(dp[i][i+length-1]==(num[i+length-1]+dp[i][i+length-1-1]))
                    temp=k;
                }
                else
                {
                    dp[i][i+length-1]=max(dp[i][i+length-1],num[k]+dp[i][k-1]*dp[k+1][i+length-1]);
                    if(dp[i][i+length-1]==(num[k]+dp[i][k-1]*dp[k+1][i+length-1]))
                    temp=k;
                }
                
            }
            root[i][i+length-1]=temp;
        }
    }
            
        
    
    cout<<dp[1][n]<<endl;
    p(1,n);
    return 0;}


