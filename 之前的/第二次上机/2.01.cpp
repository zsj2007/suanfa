#include<stdio.h>
#include<stdlib.h>
typedef struct Node{
	int num;
	struct Node* next;
} Node;
Node* createNode(int a)
   {
   	Node* newnode=(Node*)malloc(sizeof(Node));
   	if(newnode==NULL)
   	return NULL;
   	newnode->num=a;
   	newnode->next=NULL;
   	return newnode;
   	
   }
    Node* deleteNode(Node* head,int x)
   {
   	Node* tmp;
   	tmp=head;
   	if(tmp==NULL)
   	return NULL;
   	if(tmp->num==x)
   	{
   		head=tmp->next;
   		tmp->next=NULL;
   		free(tmp);
		   //把tmp指向的那个结构体占用的空间放出去 
		   return head;
	   }
	   
	   Node* prev;
	   Node* temp;
	    temp=head->next;
	    prev=head;
   	while(temp!=NULL)
   	{
   		if(temp->num==x)
   		break;
   		temp=temp->next;
   		prev=prev->next;
	   }
	   //关键——如果找不到x依然结束？
	   if(temp==NULL)
	   return head; 
	   prev->next=temp->next;
	   temp->next=NULL;
	   free(temp);
	   return head;
   }
   
   

Node* insert_after_x(Node* head,int x,int y)
{
	int temp;
	Node* tmp;
	tmp=head;
	while(tmp->num!=x&&tmp!=NULL)
	{
		tmp=tmp->next;
		
	}
	Node* newnode=createNode(y);
	newnode->next=tmp->next;
	tmp->next=newnode; 
	return head;
}

int questionx(Node* head,int x)
{
	int temp;
	Node* tmp;
	tmp=head;
	while(tmp->num!=x&&tmp!=NULL)
	{
		tmp=tmp->next;
		
	}
	Node* next;
	next=tmp->next;
	if(next==NULL)
	return 0;
	else
	return next->num;	
}

Node* adelete(Node* head,int x)
{
	int temp;
	Node* tmp;
	tmp=head;
	while(tmp->num!=x&&tmp!=NULL)
	{
		tmp=tmp->next;
		
	}
	tmp=tmp->next;
	if(tmp==NULL)
	return head;
	temp=tmp->num;
	head= deleteNode(head,temp);
	return head;
}
int main()
{
	int q,x,y;
	Node* first=createNode(1);
	Node* head=first;
	scanf("%d",&q);
	int i,j,k;
	for(i=0;i<q;i++)
	{
		scanf("%d",&j);
		if(j==1)
		{
			scanf("%d %d",&x,&y);
			head= insert_after_x(head,x,y);
		}
		else if(j==2)
		{
			scanf("%d",&x);
			int temp;
			temp=questionx(head,x);
			printf("%d\n",temp);
		}
		else
		{
			scanf("%d",&x);
			head=adelete(head,x);
		}
	}
	return 0;
}
