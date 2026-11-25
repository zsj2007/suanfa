#include<stdio.h>
int m;
long long ans[55];
int main()
{
	scanf("%d",&m);
	ans[1]=1,ans[2]=2,ans[3]=4;ans[4]=8;;
	int i;
	for(i=5;i<=50;i++)
	ans[i]=ans[i-1]+ans[i-2]+ans[i-3]+ans[i-4];
	for(i=0;i<m;i++)
	{
		int tmp;
		scanf("%d",&tmp);
		printf("%lld\n",ans[tmp]);
	}
	return 0;
}
