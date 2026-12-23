#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include<stdlib.h>
int n,k;
int temp;
int num[100000];
typedef struct node{
	int name;
	struct node* next;
} Node;
 Node* createNode(int a)
   {
   	Node* newnode=(Node*)malloc(sizeof(Node));
   	if(newnode==NULL)
   	return NULL;
   	newnode->name=a;
   	newnode->next=NULL;
   	return newnode;
   	
   }
   /*Node* deleteNode(Node* head,int x)
   {
   	Node* tmp;
   	tmp=head;
   	if(tmp==NULL)
   	return NULL;
   	if(tmp->name==tmp->next->name)
   	return NULL;
   	if(tmp->name==x)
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
   		if(temp->name==x)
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
   }*/
int main()
{
	scanf("%d %d",&n,&k);
	int i;
	for(i=0;i<k;i++)
	{
		scanf("%d",&num[i]);
	}
	Node* head;
	head=createNode(1);
	Node* tmp=head;
	Node*temp;
	for(i=2;i<=n;i++)
	{
		temp=createNode(i);
		tmp->next=temp;
		tmp=temp;
	}
	Node* tail=tmp;
	tmp->next=head;
	
	
	for(i=0;i<k;i++)
	{
		Node* cur=head;
		Node* prev=tail;
		int tmp=1;
		while(tmp!=num[i])
		{
			prev=cur;
		cur=cur->next;
			tmp++;
		}
		
		head=cur->next;
		tail=prev;
		printf("%d ",cur->name);
		if(cur==cur->next)
			{
				free(cur);
					break;
					
				}
		
		prev->next=cur->next;
		free(cur);
	

		
	}
	
	return 0;
}

