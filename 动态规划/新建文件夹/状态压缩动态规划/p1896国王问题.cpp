/*#include<bits/stdc++.h>
using namespace std;
int n,k;
int limit,max1;
#define M 10000
bool check(int a);
bool check_mid(int a,int b);
int accumulate_k(int a);
int dp[12][M][200];
int re[M];
long long ans;
vector<pair<int,int>> valid_state;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>k;
    limit=1<<n;
    max1=limit-1;
    for(int i=0;i<=max1;i++)
    {
        if(check(i))
        {
            dp[1][i][accumulate_k(i)]=1;
            valid_state.push_back({i,accumulate_k(i)});
            re[i]=valid_state.size()-1;
        }
    }
    for(int layer=2;layer<=n;layer++)
    {
        vector<pair<int,int>> temp_valid_state;
        for(int cur=0;cur<valid_state.size();cur++)
        {
            
              for(int pre=0;pre<valid_state.size();pre++)
        {
            if(check_mid(valid_state[cur].first,valid_state[pre].first))
            {
                if(accumulate_k(valid_state[cur].first)+valid_state[pre].second<=k)
                {
                  dp[layer][valid_state[cur].first][accumulate_k(valid_state[cur].first)+valid_state[pre].second]+=dp[layer-1][valid_state[pre].first][valid_state[pre].second];
                  temp_valid_state.push_back({valid_state[cur].first,accumulate_k(valid_state[cur].first)+valid_state[pre].second});
                  if(layer==n)
                  {
                    ans+=dp[layer][valid_state[cur].first][accumulate_k(valid_state[cur].first)+valid_state[pre].second];
                  }
                }
            }

             
        }
        valid_state.erase(valid_state.begin(),valid_state.end());
        valid_state=temp_valid_state;

        }

    }
    cout<<ans<<endl;
    return 0;
    
}
bool check(int a)
{
    if((((a<<1)&a)==0)&&(((a>>1)&a)==0))
    return true;
    else{
        return false;
    }

}
bool check_mid(int a,int b)
{
    if(((a&&b)==0)&&((((a<<1)&b)==0)&&(((a>>1)&a)==0)))
    {
        return true;
    }
    else{
        return false;
    }
}
int accumulate_k(int a)
{
    int ans=0;
    while(a!=0)
    {
        if((a&1)==1)
        {
            ans++;
        }
        a>>1;

    }
    return ans;
}
*/
#include<bits/stdc++.h>
using namespace std;

int n,k;
int limit,max1;

#define M 512  // 修改：n<=9，最多512种行状态

bool check(int a);
bool check_mid(int a,int b);
int accumulate_k(int a);

// 修改：long long，缩小数组
long long dp[12][M][82];

int re[M];
long long ans;
vector<pair<int,int>> valid_state;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin>>n>>k;

    limit=1<<n;
    max1=limit-1;

    for(int i=0;i<=max1;i++)
    {
        if(check(i))
        {
            if(accumulate_k(i)<=k)
                dp[1][i][accumulate_k(i)]=1;

            valid_state.push_back({i,accumulate_k(i)});
            re[i]=valid_state.size()-1;
        }
    }

    for(int layer=2;layer<=n;layer++)
    {
        

        for(int cur=0;cur<valid_state.size();cur++)
        {
            for(int pre=0;pre<valid_state.size();pre++)
            {
                if(check_mid(
                    valid_state[cur].first,
                    valid_state[pre].first))
                {
                    // 修改：当前行增加的国王数量
                    int add=valid_state[cur].second;

                    // 修改：枚举累计国王数量
                    for(int used=add;used<=k;used++)//现在至少放置了add个，上一层可以0～k-used个
                    {
                        dp[layer][valid_state[cur].first][used]
                        +=dp[layer-1][valid_state[pre].first][used-add];
                    }
                }
            }
        }
    }

    // 修改：最后统一统计答案
    for(int cur=0;cur<valid_state.size();cur++)
    {
        ans+=dp[n][valid_state[cur].first][k];
    }

    cout<<ans<<endl;

    return 0;
}

bool check(int a)
{
    if((((a<<1)&a)==0)&&(((a>>1)&a)==0))
        return true;
    else
        return false;
}

bool check_mid(int a,int b)
{
    // 修改：&& 改成 &，右移后与 b 比较
    if(((a&b)==0)&&
       (((a<<1)&b)==0)&&
       (((a>>1)&b)==0))
    {
        return true;
    }
    else
    {
        return false;
    }
}

int accumulate_k(int a)
{
    int ans=0;

    while(a!=0)
    {
        if((a&1)==1)
        {
            ans++;
        }
        a>>=1;
    }

    return ans;
}