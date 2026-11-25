#include<stdio.h>
#include<stdlib.h>
#include<string.h>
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
node* fu[1000005];
int main()
{
    node* head;
    head=(node*)malloc(sizeof(node));
    head->id=0;
    head->next=NULL;
    head->prev=NULL;
    node* rp=head;
    int m;
    scanf("%d",&m);
    for(int i=0;i<m;i++)
    {
        char s[20];
        int n;
        scanf("%s",s);
        if (strcmp(s, "FORWARD") == 0)
        {
            scanf("%d",&n);
            node* tmp=newnode(n);
            rp->next=tmp;
            tmp->prev=rp;
            rp=rp->next;
             printf("%d\n",rp->id);

        }
       if (strcmp(s, "BACK") == 0)
        {
            if(rp->id!=0)
            {
                rp=rp->prev;
            
                rp->next=NULL;
                 printf("%d\n",rp->id);
            }
        }
        if (strcmp(s, "SAVE") == 0)
        {
            int n;
            scanf("%d",&n);
            fu[n]=head;
             printf("%d\n",rp->id);
        }
        if (strcmp(s, "LOAD") == 0)
        {
            int n;
            scanf("%d",&n);
            head=fu[n];
            rp=head;
            while(rp->next!=NULL)
            {
                rp=rp->next;
            }
             printf("%d\n",rp->id);

        }
       

    }
    return 0;
}