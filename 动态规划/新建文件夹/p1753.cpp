#include<stdio.h>
#include<string.h>
#define M 200005
#define INF 4000000000000000000LL
long long map[M][M];
long long  p[M];
long long min(long long a,long long b)
{
	if(a>=b)
	return b;
	else
	return a;
}
int main()
{
	int n;
	scanf("%d",&n);
	int i,j,k;
	for(i=0;i<=n;i++)
	{
		scanf("%lld",&p[i]);
	}
	
	int len;
	for(len=1;len<=n;len++)
	{
	for(i=0;i+len<=n;i++)
	{
		j=i+len-1;
			if(i==j)
			{
				map[i][j]=0;
				
			}
			else
			{
				long long temp=INF;
				for(k=i;k<j;k++)
				{
				
			
			temp=min(temp,map[i][k]+map[k+1][j]+p[i]*p[k+1]*p[j+1]);//*****
			
			}
			map[i][j]=temp;
		
}}}
//int x,y;
//scanf("%d %d",&x,&y);
printf("%lld",map[0][n-1]);
return 0;
}

