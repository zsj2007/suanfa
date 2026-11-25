#include<stdio.h>

int n;
int x1,y_1,x2,y2;
int map[1005][1005];
typedef  struct node{
    int x;
    int y;
    int idx;
}node;
int visit[1005][1005];
node deque[1000000];
int head=0,tail=-1;
int main()
{
    scanf("%d%d%d%d%d",&n,&x1,&y_1,&x2,&y2);
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            scanf("%d",&map[i][j]);
        }


    }
    if (x1 == x2 && y_1 == y2)
{
    printf("0\n");
    return 0;
}
if (map[x1][y_1] == 1)
{
    printf("-1\n");
    return 0;
}
    deque[++tail].x=x1,deque[tail].y=y_1,deque[tail].idx=0;
    visit[x1][y_1]=1;
    int lun=0;
    int flag=0;
    while(1)
    {
         
        while(head<=tail&&deque[head].idx==lun)
        {
           
            node tmp=deque[head];
            head++;
            node t1,t2,t3,t4;
            t1.x=tmp.x;
            t1.y=tmp.y-1;
            t1.idx=lun+1;
            t2.x=tmp.x+1;
            t2.y=tmp.y;
            t3.x=tmp.x;
            t3.y=tmp.y+1;
            t4.x=tmp.x-1;
            t4.y=tmp.y;
            t2.idx=lun+1;
            t3.idx=lun+1;
            t4.idx=lun+1;
           
            if(t1.x>0&&(t1.y>0&&(t1.x<=n&&(t1.y<=n&&(visit[t1.x][t1.y]==0&&(map[t1.x][t1.y]==0))))))
            {deque[++tail]=t1,visit[t1.x][t1.y]=1;
                if(t1.x==x2&&t1.y==y2)
                {
                    
                    flag=1;
                }}
             if(t2.x>0&&(t2.y>0&&(t2.x<=n&&(t2.y<=n&&(visit[t2.x][t2.y]==0&&(map[t2.x][t2.y]==0))))))
           {deque[++tail]=t2,visit[t2.x][t2.y]=1;
             if(t2.x==x2&&t2.y==y2)
                {
                    
                     flag=1;
                     
                }}
             if(t3.x>0&&(t3.y>0&&(t3.x<=n&&(t3.y<=n&&(visit[t3.x][t3.y]==0&&(map[t3.x][t3.y]==0))))))
            {deque[++tail]=t3,visit[t3.x][t3.y]=1;
                 if(t3.x==x2&&t3.y==y2)
                {
                    
                     flag=1;
                     
                }}
             if(t4.x>0&&(t4.y>0&&(t4.x<=n&&(t4.y<=n&&(visit[t4.x][t4.y]==0&&(map[t4.x][t4.y]==0))))))
            {deque[++tail]=t4,visit[t4.x][t4.y]=1;
                 if(t4.x==x2&&t4.y==y2)
                {
                    
                    flag=1;
                    
                }}
               


        }
        
        lun++;
        if(flag==1)
        break;
         if(tail<head)
         {flag=2;
        break;}

    }
   if(flag==2)
    printf("-1");
    else if(flag==1)
    printf("%d",lun);
    return 0;

    
}