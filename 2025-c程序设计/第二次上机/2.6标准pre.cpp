首先考虑没有 LOAD 怎么做。既然剧情节点向前推进时只会创建新的节点（而不走到
之前的节点），那么除了最开始的节点以外，每个节点的上一个节点其实是确定且唯
一的。
由于所有的节点只能通过向后退（BACK ）到达，所以我们每个节点只要存储每个节
点的上一个节点的地址，根据递归的思想，就等效于存储了整条路径。这可以用链表
来实现。而且，我们每次的询问都是问从前到后的最后一个节点（也就是倒过来的第
一个节点），因此，对于询问直接开一个指向当前节点的指针就可以了。如果是
BACK ，直接跳到这个节点指向的上一个节点；如果是 FORWARD ，那么就新建一个指
向当前位置的节点，并将这个指针跳到新节点上。
那么如果有 LOAD 呢？我们发现这个 LOAD 实际上是直接传送到之前停留过的节点，
那么我们直接开一个指针数组，在 SAVE 的时候存当前的节点，在 LOAD 的时候直接
让当前的指针跳到存储的节点（或者标题界面）就可以了。
示例代码
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct node
{
int pic;
struct node* pre;
}node;
int q;
node *title,*now=NULL;
node *backup[1000005]; //用于SAVE操作保存地址
node *usednode[1000005]; //这个数组用于记录用过的所有节点，方便程序运行结束之后统一处理
char op[10];
int usecnt=0;
void forward(int x)
{
node* p = (node *)malloc(sizeof(node)); //新建一个节点
usednode[usecnt]=p; //存储这个用过的节点的地址
usecnt++;
p->pic = x; //新建节点存储的场景为x
p->pre = now; //新建节点的前一个节点应当为当前节点
now = p; //将当前位置移动到新节点
}
void back()
{
if(now->pre == NULL) return; //处于标题界面时不执行操作
now = now->pre;
}
void save(int x)
{
backup[x]=now;
}
void load(int x)
{
if(backup[x]==NULL) now=title;
else now=backup[x];
}
int main()
{
scanf("%d",&q);
memset(backup,0,sizeof(backup));
memset(usednode,0,sizeof(usednode));
title = (node *)malloc(sizeof(node)); //标题界面的节点
title->pic = 0;
title->pre = NULL;
usednode[usecnt]=title;
usecnt++;
now=title;
while(q>0)
{
q--;
scanf("%s",op);
switch(op[0]) //注意到四个命令的首字母不同，因此可以直接用首字母进
行判断
{
case 'F':
{
int x;
scanf("%d",&x);
forward(x);
break;
}
case 'B':
{
back();
break;
}
case 'S':
{
int x;
scanf("%d",&x);
save(x);
break;
}
case 'L':
{
int x;
scanf("%d",&x);
load(x);
break;
}
}
printf("%d\n",now->pic);
}
for(int i=0;i<usecnt;i++)
{
free(usednode[i]);
}
return 0;
}
