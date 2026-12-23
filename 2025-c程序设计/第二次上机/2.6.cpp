#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

typedef struct node{
	int num;
	struct node* next;
} node;
node* headl[1000000];
node* create_newnode(node* head,int a)
{
	node* tmp=head;
	while(tmp->next!=NULL)
	{
		tmp=tmp->next;
	}
	node* newnode=(node*)malloc(sizeof(node));
	newnode->num=a;
	newnode->next=NULL;
	tmp->next=newnode;
	return head;
	
}
node* delete_node(node* head)
{
	node* tmp=head;
	if(tmp->next==NULL)
	return head;
	while(tmp->next->next!=NULL)
	{
		tmp=tmp->next;
		
	}
	node* temp=tmp->next;
	tmp->next=NULL;
	free(temp);
	return head;
}
void save(node* head,node* headll)
{
  node* tmp=head;
  while(tmp!=NULL)
  {
  headll=create_newnode(headll,tmp->num) ;
  tmp=tmp->next;
}
 
} 

node* new_link(node* head,node* in)
{
	while(head->next!=NULL)
	{
		head=delete_node(head);
	}
	node* temp=head;
	head->next=NULL;
	free(temp);
	node* tmp;
	tmp=in;
	while(tmp!=NULL)
	{
		head=create_newnode(head,tmp->num);
		tmp=tmp->next; 
	 } 
	 return head;
 } 
 
 
 int hou(node* head)
 {
 	node* tmp=head;
 	
 	while(tmp->next!=NULL)
 	{
 		tmp=tmp->next;
		 	 }
		 	 return tmp->num;
 }





int main()
{
	
int q;
scanf("%d",&q);
int i;
node* nod=(node*)malloc(sizeof(node));
nod->num=0;
nod->next=NULL;
node* head; 
head=nod;

for(i=0;i<q;i++)
{

char cmd[20];
int x;
scanf("%s",cmd);
if(strcmp(cmd,"FORWARD")==0)
{
scanf("%d",&x);
head=create_newnode(head,x);}
if(strcmp(cmd,"BACK")==0)
{
	head=delete_node(head);
}
if(strcmp(cmd,"SAVE")==0)
{
	scanf("%d",&x);
	save(head,headl[x]);
}
if(strcmp(cmd,"LOAD")==0)
{
	scanf("%d",&x);
	head=new_link(head,headl[x]);
}
int num=hou(head);
printf("%d\n",num);
}
}
