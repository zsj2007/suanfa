#include<stdio.h>

#define INF 1000000000000LL

int main()
{
	int n=5;
	long long dist[5][5]={
	{0,3,8,INF,-4}, 
	{INF,0,INF,1,7},
	{INF,4,0,INF,INF},
	{2,INF,-5,0,INF},
	{INF,INF,INF,6,0}
		
	};
	for(int k=0;k<n;k++)
	{
	for(int i=0;i<n;i++)
	{
		if(dist[i][k]>=INF)
		continue;
		for(int j=0;j<n;j++)
		{
			if(dist[k][j]>=INF)
			continue;
			long long tmp=dist[i][k]+dist[k][j];
			if(tmp<dist[i][j])
			dist[i][j]=tmp;
		}
	}
	}
	for(int k=0;k<n;k++)
	{
		for(int y=0;y<n;y++)
	{
		if(dist[k][y]>=INF/2)
		printf("INF ");
		else
		printf("%lld ",dist[k][y]);
	}
	printf("\n");
}
return 0;}
		
	
