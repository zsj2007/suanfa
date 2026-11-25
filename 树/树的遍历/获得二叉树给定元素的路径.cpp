#include <stdio.h>
#include <stdlib.h>
# define MAX 10000
int stack[MAX]; 
int top=-1;
// 二叉树节点
typedef struct BiTNode
{
    int data;
    struct BiTNode *lchild, *rchild;
}BiTNode, *BiTree;
// 前序输入建树 -1 为空
BiTree CreateTree()
{
    int val;
    scanf("%d", &val);
    if(val == -1)
        return NULL;
    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = val;
    T->lchild = CreateTree();
    T->rchild = CreateTree();
    return T;
}
int lujing(BiTree head,int mu)
{
	int a,b; 
	if(head==NULL)
	{
		return 1 ;
	}
	stack[++top]=head->data;
	if(head->data==mu)
	{
		
		//printf("%d\n",stack[top]);
		return 0;
	}
	else
	{
	
	//printf("%d\n",stack[top]);
	/*if(head->lchild==NULL&&head->rchild==NULL)
	{
		top--;
		return 1;
	}*/
	a=lujing(head->lchild,mu);
	b=lujing(head->rchild,mu);
	if(a==1&&b==1)
	{
		top--;
		return 1;
	}}
	return 0;
	
}
int main()
{
	BiTree head;
	head=CreateTree();
	int mu;
	scanf("%d",&mu);
	lujing(head,mu);
	int i;
	for(i=0;i<=top;i++)
	{
		printf("%d ",stack[i]);
	}
	return 0;
}
