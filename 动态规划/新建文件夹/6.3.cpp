#include<stdio.h>

#define INF 1000000000000LL
int dist[505][505];
int main()
{
	int n,m;
	scanf("%d %d",&n,&m);
	int aa;
	for(aa=0;aa<m;aa++)
	{
		int x,y;
		scanf("%d %d",&x,&y);
		dist[x-1][y-1]=1;	}
	for(int bb=0;bb<n;bb++)
	{
	dist[bb][bb]=1;
	}
	for(int k=0;k<n;k++)
	{
	for(int i=0;i<n;i++)
	{
		if(dist[i][k]==0)
		continue;
		for(int j=0;j<n;j++)
		{
			if(dist[k][j]==0)
			continue;
			
			dist[i][j]=1;
		}
	}
	}
	for(int k=0;k<n;k++)
	{
		for(int y=0;y<n;y++)
	{
		
		printf("%d",dist[k][y]);
	}
	printf("\n");
}
return 0;}
		
	
