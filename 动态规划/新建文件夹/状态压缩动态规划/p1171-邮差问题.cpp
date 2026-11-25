#include<bits/stdc++.h>
#define INF 10000000
#define MAXN 1100010
using namespace std;
int w[21][21],dp[MAXN][21];

int n;
int main()
{
    cin>>n;
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        cin>>w[i][j];
    }
    int up_limit=(1<<n)-1;
    memset(dp,0x3f,sizeof(dp));
    dp[1][1]=0;
    for(int s=0;s<=up_limit;s++)
    {
        int valid_cnt=0;
        vector<int>valid_state(21);
        for(int i=0;i<n;i++)
        {
            // if(((1<<i)&s)==1)  不对，与完可以是10,100,……
            if((1<<i)&s)//自动转换为bool,或者写 if(((s>>i)&1)==1),逻辑运算打齐括号
            {
                valid_state[++valid_cnt]=i+1;
            }
        }
        
        for(int i=1;i<=valid_cnt;i++)
        {
            for(int j=1;j<=valid_cnt;j++)
            {
                if(i!=j)
                {
                    dp[s][valid_state[i]]=min(dp[s][valid_state[i]],dp[s^(1<<(valid_state[i]-1))][valid_state[j]]+w[valid_state[j]][valid_state[i]]);
              
                }
            }
        }
    }
    int ans=INF;
    for(int i=1;i<=n;i++)
    {
        ans=min(ans,dp[up_limit][i]+w[i][1]);
       
    }
     cout<<ans<<endl;
    return 0;

}

//dp[(包含当前位置的mask)][(mask下合法的当前位置)]=dp[mask去掉mask下合法的另外一个位置得到mask1][mask下合法的另外一个位置]