#include<stdio.h>
#include<stdlib.h>
typedef struct{
	long long num;
	int index;
}number;
number nu[1000000];
int n,q;
int i,j;
long long k;
int min,max;
int sum;
int rise(const void*a,const void*b)
{
	number* a1=(number*)a;
	number* b1=(number*)b;
	if((*a1).num>(*b1).num)
	return 1;
	else if((*a1).num<(*b1).num)
	return -1;
	else if((*a1).num==(*b1).num)
	return (*a1).index-(*b1).index;
}
 int zheban1(number c[],int shu,long long mu)
{
	int l=0;
	int y=shu;
	while(l<y)
	{
		int mid=(l+y)/2;
		if(c[mid].num>=mu)
		y=mid;
		else
		l=mid+1;
	}
	return l;
}
int zheban2(number c[],int shu,long long mu)
{
	int l=0;
	int y=shu;
	while(l<y)
	{
		int mid=(l+y)/2;
		if(c[mid].num>mu)
		y=mid;
		else
		l=mid+1;
	}
	return l;
}






int main()
{
	scanf("%d %d",&n,&q);
	for( i=0;i<n;i++)
	{
		scanf("%lld",&nu[i].num);
		nu[i].index=i;
	}
	qsort(nu,n,sizeof(nu[0]),rise);
	for(i=0;i<q;i++)
	{
		scanf("%lld",&k);
		min=zheban1(nu,n,k);
		max=zheban2(nu,n,k);
		int xiabiao;
		if(min==max)
		{
		xiabiao=-1;
		sum=0;}
		else 
		{
		xiabiao=nu[min].index;
		sum=max-min;
		
	   }
		printf("%d %d\n",xiabiao,sum);
	}
	return 0;
}
