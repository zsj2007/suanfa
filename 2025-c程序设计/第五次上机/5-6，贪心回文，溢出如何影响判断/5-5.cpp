#include<stdio.h>
#include<math.h>
int n;
long long h[100005];
long long delta[100005];//真他妈傻逼，delta*delta会爆int 
long long sum;
int main()

{
	scanf("%d",&n);
	int i;
	for(i=0;i<n;i++)
	{
		scanf("%lld",&h[i]);
	}
	for(i=0;i<n/2;i++)
	{
		delta[i]=h[i]-h[n-1-i];
	}
	for(i=0;i<n/2;i++)
	{
		if(delta[i]==0)
		continue;
		else if(delta[i]*delta[i+1]>=0)
		{
			if(abs(delta[i])>=abs(delta[i+1]))
			{
				delta[i+1]=0;
				sum+=abs(delta[i]);
				 
			}
			else
			{
				sum+=abs(delta[i]);
				delta[i+1]-=delta[i];
			}
		
	}
	else if(delta[i]*delta[i+1]<0)
	{
		sum+=abs(delta[i]);
	}
	
	
	
 } 
 printf("%lld",sum);
 return 0;
}
 #include<stdio.h>
#include<math.h>

int n;
long long h[100005];
long long delta[50005];
long long sum = 0;

int main()
{
    scanf("%d", &n);
    
    for(int i = 0; i < n; i++)
    {
        scanf("%lld", &h[i]);
    }
    
    for(int i = 0; i < n/2; i++)
    {
        delta[i] = h[i] - h[n-1-i];
    }
    
    for(int i = 0; i < n/2 - 1; i++)  // 修复：避免越界
    {
        if(delta[i] == 0)
            continue;
        else if(delta[i] * delta[i+1] >= 0)  // 同号
        {
            if(abs(delta[i]) >= abs(delta[i+1]))
            {
                delta[i+1] = 0;
                sum += abs(delta[i]);
            }
            else
            {
                sum += abs(delta[i]);
                delta[i+1] -= delta[i];
            }
        }
        else  // 异号
        {
            sum += abs(delta[i]);
            // delta[i] 已处理，不需要显式置 0
        }
    }
    
    // 修复：处理最后一个 delta
    if(n/2 > 0)
    {
        sum += abs(delta[n/2-1]);
    }
    
    printf("%lld\n", sum);
    return 0;
}

 
 
