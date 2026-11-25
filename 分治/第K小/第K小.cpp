#include<stdio.h>
int n,k;
int num[5000005];
int xuan(int left,int right)
{
	int i=left-1; 
	int temp=num[right];
	int j;
	for(j=left;j<right;j++)
	{
		if(num[j]<temp)
		{
			i++;
			int tmp=num[j];
			num[j]=num[i];
			num[i]=tmp;
		}
	}
	i++;
		int tmp=num[right];
			num[right]=num[i];
			num[i]=tmp;
	return i;
}
int bi(int left,int right,int k)
{
	if(left == right)
    return num[left];
	int tmp=xuan(left,right);
	if(tmp==k)
	return num[tmp];
	else if(tmp>k)
	{
		return bi(left,tmp-1,k);
	}
	else
	/*return bi(tmp+1,right,k-tmp-1);*/ 
	return bi(tmp+1,right,k);
}
int main()
{
	scanf("%d %d",&n,&k);
	int i;
	for(i=0;i<n;i++)
	{
		scanf("%d",&num[i]);
		
	}
	int w=bi(0,n-1,k);
	printf("%d",w);
	return 0;
}
