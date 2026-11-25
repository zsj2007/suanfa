#include<stdio.h> 
int eular(int n)
{
	int ans=n;
	for(int i=2;i*i<=n;i++)
	{
		if(n%i==0)
		{
			ans=(ans/i)*(i-1);
			while(n%i==0)
			n/=i;
		}
	}
	if(n!=1)
	//ans=ans-1;
	ans=(ans/n)*(n-1);
return ans;
	
	
 } 
 
 int main()
 {
 	int n;
 	scanf("%d",&n);
 	int tmp=eular(n);
 	printf("%d",tmp);
 	return 0;
 }
