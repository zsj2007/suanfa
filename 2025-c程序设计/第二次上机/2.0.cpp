#include<stdio.h>
#include<stdlib.h>
typedef struct Node{
	int num;
	struct Node* next;
} node;




   Node* createNode(int a)
   {
   	Node* newnode=(Node*)malloc(sizeof(Node));
   	if(newnode==NULL)
   	return NULL;
   	newnode->num=a;
   	newnode->next=NULL;
   	return newnode;
   	
   }
   
   
   
   Node* insertFirst(Node* head,int b)
   {
   	
   	Node* newnode=createNode(b);
   	if(newnode==NULL)
   	return head;
   	  newnode->next=head;
   	  head=newnode;
	   return head; 	
   }
   
   
   
   void printlist(Node* head)
   {
   	Node* p;
   	p=head;
   	while(p!=NULL)
   	{
   		printf("%d ",p->num);
   		p=p->next;
	   }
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
		   //��tmpָ����Ǹ��ṹ��ռ�õĿռ�ų�ȥ 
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
	   
	   if(temp==NULL)
	   return head; 
	   prev->next=temp->next;
	   temp->next=NULL;
	   free(temp);
	   return head;
   }
   
   Node* dummy_delete(Node* head,int x)
   {
   	Node dummy;
   	dummy.num=0;
   	dummy.next=head;
   	Node *new_head=&dummy;
   	Node* tmp;
   	tmp=new_head->next;
   	Node* prev=new_head;
   	//while(tmp->num!=x&&tmp!=NULL)  ���жϷǿ���-> 
   	while(tmp!=NULL&&tmp->num!=x)
   	{
	   tmp=tmp->next;
	   prev=prev->next;
   	
   	
	} 
	if(tmp==NULL)
	return dummy.next;
	prev->next=tmp->next;
	tmp->next=NULL;
	free(tmp);
	return dummy.next;}
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   Node* everywhereinsert1(Node* head,int x,int y)
   {
   	Node* tmp;
   	tmp=head;
   	if(tmp==NULL)
   	return NULL;
   	while(tmp!=NULL)
   	{
   		if(tmp->num==x)
   		break;
   		tmp=tmp->next;
	   }
	   if(tmp==NULL)
	   return head;
	   Node* newnode=createNode(y);
	   newnode->next=tmp->next;
	   tmp->next=newnode;
	   return head;
   }
   
   Node* everywhereinsert2(Node* head,int x,int y)
   {
   	Node* tmp;
   	tmp=head;
   	if(tmp==NULL)
   	return NULL;
   		while(tmp!=NULL)
   	{
   		if(tmp->num==x)
   		{
   			Node* newnode=createNode(y);
   			 newnode->next=tmp->next;
   			 tmp->next=newnode;
   			 tmp=tmp->next;
   			 tmp=tmp->next;
   			 continue;
		   }
		   tmp=tmp->next;
   }
   return head;}
   
   Node* insertatposition(Node* head,int i,int z)
   {
   	Node* tmp=head;
   	
   	if(i==1)
   	{
   		Node* newnode=createNode(z);
   		newnode->next=head; 
   		head=newnode;
   		return head;
	   }
	   int k=1;
	   /*for(k=1;k<i;k++)
	   tmp=tmp->next;
	   Node* newnode=createNode(z);*/
	    // �ߵ��� i-1 �����
    while (tmp != NULL && k < i - 1)
    {
        tmp = tmp->next;
        k++;
    }
	   // i ������������
       if (tmp == NULL)
        return head;
   		Node* newnode=createNode(z);
   		newnode->next=tmp->next;
   		tmp->next=newnode;
   		return head;
   		
   		
   		
   	
   	
   	
   }
   
   
   
  /* Node* rewardnode(Node* head)
{
Node*tmp=head
	while(tmp!=NULL)
	{
		temp=tmp->num;
		tmp=tmp->next;
		
	
		head=insertfirst(head,temp);
	}
	return head;
	
   }   */
   
    Node* rewardnode2(Node* head)
    {
    	Node* prev=NULL;
    	Node* cur=NULL;
    	Node* fut=NULL;
    	cur=head;
    	if(cur==NULL)//������->next����δ������Ϊ 
    	return NULL;
    	fut=cur->next;
    	while(fut!=NULL)
    	{
    		cur->next=prev;
    		prev=cur;
    		cur=fut;
    		fut=fut->next;
    		
		}
		cur->next=prev;//�߽��������˼�� 
		Node*newhead=cur;
		return newhead;
	}
	
	
	
   
   Node* reversebetween(Node*head,int m,int n)
   {
   	Node* a,b,c,d;
   	
   	Node* cmp=head;
   	if(head==NULL)
   	return NULL;
   	if(m!=1)
   	{
   		
	   
   	int i;
   	for(i=2;i<m;i++)
   	{
   		cmp=cmp->next;
	   }
	   a=cmp;
	   b=cmp->next;
	   cmp=head;
	   for(i=1;i<n;i++)
   	{
   		cmp=cmp->next;
	   }
	   c=cmp;
	   d=cmp->next;
	   Node* prev=NULL;
    	Node* cur=NULL;
    	Node* fut=NULL;
    	prev=d;
    	cur=b;
    	fut=b->next;
	   while(fut!=d)
    	{
    		cur->next=prev;
    		prev=cur;
    		cur=fut;
    		fut=fut->next;
    		
		}
		cur->next=prev;
		a->next=cur;
	   
   	
   	
   	return head; 
	}
	else
	{
		int i;
   	   b=head; 
	   for(i=1;i<n;i++)
   	{
   		cmp=cmp->next;
	   }
	   c=cmp;
	   d=cmp->next;
	   Node* prev=NULL;
    	Node* cur=NULL;
    	Node* fut=NULL;
    	prev=d;
    	cur=b;
    	fut=b->next;
	   while(fut!=d)
    	{
    		cur->next=prev;
    		prev=cur;
    		cur=fut;
    		fut=fut->next;
    		
		}
		cur->next=prev;
		head=cur;
	   
   	
   	return head;
	 } }
	 
	 Node* dummy_reversebetween(Node*head,int m,int n)
	 {
	 	Node dummy;
	 	dummy.num=0;
	 	dummy.next=head;
	 	Node* head1=&dummy;
	 	if(head==NULL||m>=n)
	 	return head;//����NULL 
	 	for(i=1;i<=m-1;i++)
	 	head1=head1->next;
	 	Node* pre=head1;
	 	Node* p=pre->next;
	 	Node* prev,cur,next;
	 	prev=NULL;
	 		cur=p;
	 		next=p->next;
	 		
	 	for(i=0;i<n-m;i++)
	 	{
	 		cur->next=prev;
	 		prev=cur;
	 		cur=next;
	 		next=next->next;
		 }//Ӳ�ˣ�n��ĩβ������ 
		 cur->next=prev;
		 pre->next=cur;
		 p->next=next;
		 return dummy.next;
		 
	 }
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   
   Node* dummy_reversebetween2(Node* head, int m, int n)
{
    Node dummy;
    dummy.num = 0;
    dummy.next = head;

    if (head == NULL || m >= n)
        return head;

    Node* pre = &dummy;

    // 1. pre �ߵ��� m-1 �����
    for (int i = 1; i < m; i++) {
        pre = pre->next;
    }

    // 2. start ָ��� m �����
    Node* start = pre->next;
    Node* cur = start->next;

    // 3. ͷ�巨��ת n-m ��
    for (int i = 0; i < n - m; i++) {
        start->next = cur->next;
        cur->next = pre->next;
        pre->next = cur;
        cur = start->next;
    }

    return dummy.next;
}


Node* reverse_k_group (Node* head,int k)
{
	int sum=0;
	int i;
	Node* cmp=head;
	while (cmp!=NULL)
	{
		cmp=cmp->next;
		sum++;
	}
	int num=sum/k;
	for(i=0;i<num;i++)
	{
		head=dummy_reversebetween2(head,k*i+1;k*(i+1));
	}
	return head;
}
   
   
   
   
   
   
   
   
