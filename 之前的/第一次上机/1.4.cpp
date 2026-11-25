#include<stdio.h>
#include<stdlib.h>
int A[100005];
int n;
int s,m,t;
int arise[100005];
int adown[100005];
int i,j,k;

int rise(const void*a,const void*b)
{
	int*a1=(int*)a;
		int*b1=(int*)b;
	    if(*a1>*b1)
	    return 1;
	    else
	    return -1;
}
int down(const void*a,const void*b)
{
	int*a1=(int*)a;
		int*b1=(int*)b;
	if(*a1>*b1)
	    return -1;
	    else
	    return 1;
}
int main()
{
	scanf("%d",&n);
	for(i=0;i<n;i++)
	{
		scanf("%d",&A[i]);
		
	}
	scanf("%d %d %d",&s,&m,&t);
	for(i=0;i<m-s+1;i++)
	{
		arise[i]=A[i+s-1];
		
	}
	for(i=0;i<t-m+1;i++)
	{
		adown[i]=A[i+m-1];
		
	}
	qsort(arise,m-s+1,sizeof(int),rise);
	qsort(adown,t-m+1,sizeof(int),down);
	for(i=0;i<m-s+1;i++)
	{
		printf("%d ",arise[i]);}
		printf("\n");
	for(i=0;i<t-m+1;i++)
	{
		printf("%d ",adown[i]);
		
		}
		return 0;
 } 
