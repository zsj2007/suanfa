#include<stdio.h>
int stack[200005];
int top=-1;
int t;
int map[200005];
int main()
{
    scanf("%d",&t);
    while(t>0)
    {
        top=-1;//没有重设栈顶
        int n;
        int num[200005];
        
        scanf("%d",&n);
       for(int i=1;i<=n;i++)
        {
            int tp;
            scanf("%d",&tp);
            map[tp]=i;

        }
        for(int i=1;i<=n;i++)
        {
            int tt;
            scanf("%d",&tt);
            num[i]=map[tt];
        }
        int tmp=1;
        for(int i=1;i<=n;i++)
        {
            while((top<0||(top>=0&&stack[top]<num[i])))
            {stack[++top]=tmp;






            tmp++;}








        if(stack[top]==num[i])
        top--;//
        else{
        printf("No\n");
        break;
        }
        

         }
        if(top==-1)
        {
        printf("Yes\n");
        }
        t--;
    }
    return 0;
}