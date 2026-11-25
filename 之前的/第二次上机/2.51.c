#include<stdio.h>
#include<stdlib.h>
typedef struct node
{
    int id;
    struct node* next;
    struct node* prev;
}node;
node* newnode(int x)
{
    node* newnode=(node*)malloc(sizeof(node));
    newnode->id=x;
    newnode->next=NULL;
    newnode->prev=NULL;
    return newnode;
}
node* createlist(int n)
{
    node* head;
    if(n==0)
    return NULL;
    else{
        head=newnode(1);
        node* rep=head;
        for(int i=2;i<=n;i++)
        {
            node* tmp=newnode(i);
            rep->next=tmp;
            tmp->prev=rep;
            rep=rep->next;

        }
        rep->next=head;
        head->prev=rep;
        return head;
    }
    



}
node* delete(int y,node* head)
{
 node* tmp=head;
 for(int i=1;i<y;i++)
 {
    tmp=tmp->next;
 }
 printf("%d ",tmp->id);
 if(tmp->id!=head->id)
 {
    node* head1;
    head1=tmp->next;
    tmp->prev->next=tmp->next;
    tmp->next->prev=tmp->prev;
    return head1;
 }
 else{
    node* head1;
    head1=tmp->next;
    tmp->prev->next=head1;
    head1->prev=tmp->prev;
    return head1;
 }

}
int main()
{
    int n,m;
    scanf("%d%d",&n,&m);
    node* head;
    head=createlist(n);
    for(int i=0;i<m;i++)
    {
        int q;
        scanf("%d",&q);
        head=delete(q,head);
    }
    return 0;
}