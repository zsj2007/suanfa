#include<stdio.h>
int main(){
	long long x,n;
	long long t=1;
	scanf("%lld%lld",&x,&n);
	if(n==0)
	printf("1");
	
	else{
	
	while(n != 0)             //快速幂 
	{
		if((n&1)==1) 
		t = (t * x) % 1000000007;
		n>>=1;
		x = (x * x) % 1000000007;
	}
	printf("%lld",t);}
	return 0;
	
}
//(a + b) % MOD = (a % MOD + b % MOD) % MOD
//(a * b) % MOD = (a % MOD * b % MOD) % MOD
//(a - b) % MOD = (a % MOD - b % MOD + MOD) % MOD  // 防止负数 

