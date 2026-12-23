#include<stdio.h>
#include<string.h>
int m;
long long heap[2000005];
int j=0;
void swap(long long* a,long long* b)
{
	long long tmp=*b;
	*b=*a;
	*a=tmp;
}
void shift_up(long long i)
{
	heap[++j]=i;
	
	int m=j;
	while(m>1)
	{
		int a=m/2;
		if(heap[a]>heap[m])
		{
			swap(&heap[a],&heap[m]);
			m=a;
		}
		else
		break;
	}
	
	
	
}
void shift_down(int i)
{
	while(i*2<=j)
	{
	int q=2*i;
	if(q+1<=j&&heap[q+1]<heap[q])
	{
		q++;
	}
	if(heap[i]>heap[q])
	{
	swap(&heap[q],&heap[i]);
	i=q;}
	else
	break;
	
}
	
}
long long delete_min()
{
	long long tmp=heap[1];
	heap[1]=heap[j];
	j--;
	shift_down(1);
	return tmp;
}


int main()
{
    scanf("%d", &m);
    
    for(int i = 0; i < m; i++)
    {
        char op[50];
        scanf("%s", op); 
        
        if(op[0] == 'a')
        {
            long long ww = delete_min();
            printf("%lld\n", ww);
        }
        else
        {
            long long temp = 0;
            for(int k = 0; op[k] != '\0'; k++)
            {
                temp = temp * 10 + (op[k] - '0');
            }
            shift_up(temp);
        }
        /*
        long long tmp;
        int a=scanf("%lld",&tmp);
        if(a==1)
        {
        shift_up(tmp);
    }
    	else
    	{
    	getchar();
    printf("%lld\n",delete_min());*/                  
    }
    return 0;
}
