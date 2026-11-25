#include<stdio.h>
#include<string.h>
#define M 505
#define INF 1000000
int map[M][M];
int p[M];
int min(int a,int b)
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
		scanf("%d",&p[i]);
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
				int temp=INF;
				for(k=i;k<j;k++)
				{
				
			
			temp=min(temp,map[i][k]+map[k+1][j]+p[i]*p[k+1]*p[j+1]);//*****
			
			}
			map[i][j]=temp;
		
}}}
//int x,y;
//scanf("%d %d",&x,&y);
printf("%d",map[x-1][y-1]);
return 0;
}

