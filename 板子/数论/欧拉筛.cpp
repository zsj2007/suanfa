const int N = 1000005;

bool vis[N];       // vis[i] = true 表示不是质数
int prime[N];      // 存储质数
int cnt = 0;       // 质数数量

void sieve(int n)
{
    vis[0] = vis[1] = true;

    for(int i = 2; i <= n; i++)
    {
        if(!vis[i])
            prime[cnt++] = i;

        for(int j = 0; j < cnt && 1LL * i * prime[j] <= n; j++)
        {
            vis[i * prime[j]] = true;

            if(i % prime[j] == 0)
                break;
        }
    }
}