#include<stdio.h>
#include<stdlib.h>
int situ[205];
int front=0;
int rear=0;
int wei;
int n,a,b;

typedef struct point
{
	int aa;
	int lun;
	
}point;
point dq[205];
int visited[205];
int isv(int m)
{
	if((m>=0&&m<=n)&&visited[m]!=1)
	return 0;
	else
	return 1;
}
int ism(int m)
{
	if(m==b)
	return 1;
	else
	return 0;
}
int bfs()
{
	dq[rear].aa=a;
	dq[rear].lun=0;
	visited[a]=1;
	rear++;
	int t=0;
	int mub=0;
	while(rear>front&&mub==0)
	{
		
	
	while(rear>front&&dq[front].lun==t)
	{
	int temp=t;
	int tmp1=dq[front].aa+situ[dq[front].aa];
	int tmp2=dq[front].aa-situ[dq[front].aa];
	if(isv(tmp1)==0)
	{
	dq[rear].aa=tmp1;
	dq[rear].lun=temp+1;
	rear++;
mub+=ism(tmp1);
visited[tmp1]=1;
	}
	if(isv(tmp2)==0)
	{
	dq[rear].aa=tmp2;
	dq[rear].lun=temp+1;
	rear++;
	mub+=ism(tmp2);
	visited[tmp2]=1;
	}
	front++;}
	t++;}
	if(mub!=0)
	return t;
	else
	return -1;
	
}












int main()
{
	scanf("%d %d %d",&n,&a,&b);
	int i;
	for(i=1;i<=n;i++)
	{
		scanf("%d",&situ[i]);
		
	}
	int lunn=bfs();
	printf("%d",lunn);
	return 0; 
}
