#include<stdio.h>
#include<string.h>
#define MAX 100000
int p[MAX];
int r[MAX];
int x[MAX];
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
		
		
		tmp=max(tmp,p[j]+r[i-j]);
		
		r[i]=tmp;
		
	}
}
int main()
{
	int n,l;
	scanf("%d %d",&n,&l);
	int i;
	for(i=1;i<=n;i++)
	{int a;
		scanf("%d %d",&a,&p[i]);
		
	}
	int target=l;
	
	
	dp(target);
	printf("%d\n",r[target]);
	
	
	return 0; 
}
