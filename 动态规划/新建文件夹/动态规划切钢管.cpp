#include<stdio.h>
#include<string.h>
#define MAX 100000
int p[MAX];
int r[MAX];
int lu[MAX][MAX];
int max(int a,int b)
{
	if(a>=b)
	return a;
	else
	return b;
}
void dp(int n)
{
	int i;
	int tmp;
	for(i=1;i<=n;i++)
	{
		int cnt=0;
		int j; 
		tmp=-1;
		
		for(j=1;j<=i;j++)
		{
		
		int tt=tmp;
		tmp=max(tmp,p[j]+r[i-j]);
		if(tt!=tmp)
		{
			lu[i][cnt++]=j;
			for(int k=0;lu[i-j][k]!=-1;k++)
			{
				lu[i][cnt++]=lu[i-j][k];
			}
		}
		
		
		}
		r[i]=tmp;
		
	}
}
int main()
{
	int n;
	scanf("%d",&n);
	int i;
	for(i=1;i<=n;i++)
	{
		scanf("%d",&p[i]);
		
	}
	int target;
	scanf("%d",&target);
	memset(lu,-1,sizeof(lu));
	dp(target);
	printf("%d",r[target]);
	int w;
	for(w=0;lu[target][w]!=-1;w++)
	{
		printf("%d ",lu[target][w]);
	}
	return 0; 
}
