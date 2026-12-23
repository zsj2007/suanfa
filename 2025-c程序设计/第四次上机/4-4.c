#include<stdio.h>
int l,r;
int num[1000005];
int z[1000];
int y[1000];
int z_top,y_top;

int max;
#define bi(a,b)((a>b)?(a):(b))
int main()
{
    while(scanf("%d %d",&l,&r)!=EOF)
    {
        for(int i=l;i<=r;i++)
        {
            num[i]=1;
            max=bi(max,r);
        }
    }
    for(int i=1;i<=max;i++)
    {
        if(num[i-1]==0&&num[i]==1)
        z[z_top++]=i;
        if(num[i]==1&&num[i+1]==0)
        y[y_top++]=i;
    }
    for(int i=0;i<z_top;i++)
    {
        printf("%d %d\n",z[i],y[i]);

    }
    return 0;


}

/*
#include<stdio.h>
#define MAX_N 1000000
int range[MAX_N + 1];
int main(void)
{
int a, b, i, n;
while (scanf("%d%d", &a, &b) == 2)
{
if (b > range[a])
range[a] = b;
}
for (i = 1; i <= MAX_N; i++)
{
的if (range[i] == 0)
continue;
printf("%d ", i);
for (n = range[i]; i <= n + 1; i++)
{
if (range[i] > n)
n = range[i];
}
i--;
printf("%d\n", n);
}
return 0;*/