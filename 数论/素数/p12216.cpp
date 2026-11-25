#include<stdio.h>
# define MAX 1000000007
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
long long mypow(long long x,long long n)
 {
 	
	long long t=1;
	
	if(n==0)
	return 1;
	
	else{
	
	while(n != 0)             //¿ìËÙÃÝ 
	{
		if((n&1)==1) 
		t = (t * x) % 1000000007;
		n>>=1;
		x = (x * x) % 1000000007;
	}
	return t;
	}
	
	
 }
long long beishu()
 {
 	long long ans=1;
 	for(int i=0;i<2022;i++)
 	{
 		ans=(ans+(2022*mypow(2023,i))%MAX)%MAX;
	 }
	 return ans;
  } 
  int main()
  {
  	int a=eular(2023);
  	long long b=beishu();
  long long ans=(a*b)%MAX;
  	printf("%lld",ans);
  	return 0;
  }
