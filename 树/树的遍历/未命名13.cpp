#include<stdio.h>
#include<stdlib.h>
typedef struct node
{
	int num;
	struct node* lchild;
	struct node* rchild;
} node;
node* create_node()
{
	int tmp;
	scanf("%d",&tmp);
	if(tmp==-1)
	return NULL;
	node* a=(node*)malloc(sizeof(node));
	a->num=tmp;
	a->lchild=create_node();
	a->rchild=create_node();
	return a;
}
void preorder(node* a)
{
	if(a!=NULL)
	{
	printf("%d ",a->num);
	preorder(a->lchild);
	preorder(a->rchild);}
	else
	{
		return ;
	}

 } 
 int main()
 {
 	node* a=create_node();
 	preorder(a);
 	return 0;
 }
