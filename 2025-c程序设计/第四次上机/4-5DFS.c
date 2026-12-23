#include<stdio.h>
int x1,x2,y_1,y2;

int top=-1;
int map[1005][1005];
int n;
int visit[1005][1005];
typedef struct node{
    int x;
    int y;
    int idx;
} node;
node stack[1000005];
int judge(node b)
{
    if((b.x>0)&&(b.x<=n)&&(b.y>0)&&(b.y<=n)&&(visit[b.x][b.y]==0)&&(map[b.y][b.x]==0))//坐标是这样的，如果按照数组，【1】【2】对应的是坐标x=2,y=1,
    {
        if((b.x==x2)&&(b.y==y2))
        {return 2;}
        return 1;
    }
    return 0;
}
int main()
{
    scanf("%d%d%d%d%d",&n,&x1,&y_1,&x2,&y2);
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            scanf("%1d",&map[i][j]);
        }


    }
    
    node a,b;
    a.x=x1,a.y=y_1,a.idx=0,visit[x1][y_1]=1;
    b.x=x2,b.y=y2,b.idx=0,visit[x2][y2]=0;
    if(judge(b)==0)
    {
        printf("-1\n");
        return 0;
    }
    if(a.x==b.x&&a.y==b.y)
    {
        printf("0\n");
        printf("%d %d\n",a.x,a.y);
        return 0;
    }
    //node tt;
    //tt.x=2,tt.y=1,tt.idx=0;
    //printf("%d\n",judge(tt));
    stack[++top]=a;
    while(top>=0)
    {
        node tmp=stack[top];
        int flag=0;
        for(;tmp.idx<=4;tmp.idx++)
        {   
            if(tmp.idx==0)
            {
                node t1;
            t1.x=tmp.x;
            t1.y=tmp.y-1;
            t1.idx=0;
            if(judge(t1)==2)
            {
                visit[t1.x][t1.y]=1;
                stack[++top]=t1;
                flag=1;
                break;
            }
            else if(judge(t1)==1)
            {
                visit[t1.x][t1.y]=1;
                stack[++top]=t1;
                break;
            }

            }
            if(tmp.idx==1)
            {
                node t1;
            t1.x=tmp.x+1;
            t1.y=tmp.y;
            t1.idx=0;
            if(judge(t1)==2)
            {
              
                visit[t1.x][t1.y]=1;
                flag=1;
                stack[++top]=t1;
                break;
            }
            else if(judge(t1)==1)
            {
                
                visit[t1.x][t1.y]=1;
                 stack[++top]=t1;
                break;
            }

            }
            if(tmp.idx==2)
            {
                node t1;
            t1.x=tmp.x;
            t1.y=tmp.y+1;
            t1.idx=0;
            if(judge(t1)==2)
            {
                visit[t1.x][t1.y]=1;
                 stack[++top]=t1;
                flag=1;
                break;
            }
            else if(judge(t1)==1)
            {
                visit[t1.x][t1.y]=1;
                 stack[++top]=t1;
                break;
            }

            }
            if(tmp.idx==3)
            {
                node t1;
            t1.x=tmp.x-1;
            t1.y=tmp.y;
            t1.idx=0;
            if(judge(t1)==2)
            {
                visit[t1.x][t1.y]=1;
                 stack[++top]=t1;
                flag=1;
                break;
            }
            else if(judge(t1)==1)
            {
                visit[t1.x][t1.y]=1;
                 stack[++top]=t1;
                break;
            }

            }
            else if(tmp.idx==4)
            {
                
                top--;

            }
        }
        if(flag==1)
        break;
    }
    if(top==-1)
    {
        printf("-1\n");
        return 0;
    }
    printf("%d\n",top+1);
    for(int i=0;i<=top;i++)
    {
        printf("%d %d\n",stack[i].x,stack[i].y);
    }
   /* for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            printf("%d ",map[i][j]);
            
        }
        printf("\n");


    }*/
    return 0;}

