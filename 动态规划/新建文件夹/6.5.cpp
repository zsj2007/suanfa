#include<stdio.h>
#include<string.h>
#define MAX 100000
long long p[MAX];
long long r[MAX];
long long x[MAX];
int n,l;
#define INF  (-(1LL<<60))
long long max(long long a,long long b)
{
	if(a>=b)
	return a;
	else
	return b;
}
void dp(int m)
{
	int i;
	long long tmp;
	for(i=1;i<=m;i++)
	{
		int cnt=0;
		int j; 
		tmp=INF;
		
		for(j=1;j<=n;j++)
		{
		
		long long temp=x[j];
	 if(temp > i) continue;
        if(r[i - temp] == INF) continue;
		tmp=max(tmp,p[temp]+r[i-temp]);
	}
		r[i]=tmp;
		
	
}}
int main()
{
	
	scanf("%d %d",&n,&l);
	int i;
	for(i=1;i<=n;i++)
	{
		long long aa;
		scanf("%lld",&x[i]);
		scanf("%lld",&aa);
		p[x[i]]=max(aa,p[x[i]]);
		
	
	}
	for(i=0;i<=n;i++)
	{
		r[i]=INF;
	}
	r[0]=0;
	int target=l;
	
	
	dp(target);
	printf("%lld\n",r[target]);
	
	
	return 0; 
}
//没说要卖完
#include <stdio.h>
#define MAXL 20005

long long r[MAXL];
int len[505], pri[505];  // 分开存长度和价格

int main() {
    int n, L;
    scanf("%d %d", &n, &L);
    for (int i = 1; i <= n; i++) {
        scanf("%d %lld", &len[i], &pri[i]);
    }

    // 完全背包 DP
    for (int i = 1; i <= L; i++) {
        r[i] = r[i - 1];  // 不切 = 继承上一段（处理剩余）
        for (int j = 1; j <= n; j++) {
            if (len[j] <= i) {
                if (r[i - len[j]] + pri[j] > r[i])
                    r[i] = r[i - len[j]] + pri[j];
            }
        }
    }

    printf("%lld\n", r[L]);
    return 0;
}