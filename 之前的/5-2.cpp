#include<stdio.h>
#include<stdlib.h>
int n;
int heap[2005];
int cmp(const void* a,const void* b);
int main()
{
	scanf("%d",&n);
	int i;
	for(i=0;i<n;i++)
	{
		scanf("%d",&heap[i]);
		qsort(heap,i+1,sizeof(int),cmp);
		int j;
		for(j=0;j<=i;j++)
		printf("%d ",heap[j]);
		printf("\n");
	}
	return 0;
}
int cmp(const void* a,const void* b)
{
	int* a1=(int*)a;
	int* b1=(int*)b;
	if(*a1<=*b1)
	return -1;
	else
	return 1;
}
