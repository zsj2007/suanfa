#include<bits/stdc++.h>
using namespace std;
typedef struct node{
    int idx;
    node* prev;
    node* next;
} node;
int n,m;
node* createnode(int a)
{
    node* newnode;
    newnode=(node*)malloc(sizeof(node));
    newnode->idx=a;
    newnode->next=NULL;
    newnode->prev=NULL;
    return newnode;
}
node* createlist(int n)
{
    node* head=createnode(0);
    node* re=head;
    
    for(int j=0;j<n;j++)
    {
        node* tmp=createnode(j+1);
        
        re->next=tmp;
        tmp->prev=re;
        re=tmp;

    }
    re->next=nullptr;
return head;
}
node* diao(node* head,int l,int r)
{
    node* tpl=head;
    node* tpr=head;
    for(int i=1;i<=l;i++)
    {
        tpl=tpl->next;
    }
    for(int i=1;i<=r;i++)
    {
        tpr=tpr->next;
    }
    /*node* tprr=tpr->next;
    node* tpll=tpl->prev;

    tpll->next=tprr;
    node* hh=head->next;
    if(tprr!=NULL)
    {tprr->prev=tpll;
    
    head->next=tpl;
    tpl->prev=head;
    tpr->next=hh;
    hh->prev=tpr;}
    else{
        head->next=tpl;
        tpr->next=hh;
        tpl->prev=head;
        hh->prev=tpr;

    }*/
    if(l==1&&r==n)
    {
        
    }
    if(r==n&&l!=1)
    {
        node* tprr=tpr->next;
    node* tpll=tpl->prev;

    tpll->next=tprr;
    node* hh=head->next;
    head->next=tpl;
        tpr->next=hh;
        tpl->prev=head;
        hh->prev=tpr;
    }
    if(l==1&&r!=n)
    {
        
    }
    if(l!=1&&r!=n)
    {
        node* tprr=tpr->next;
    node* tpll=tpl->prev;

    tpll->next=tprr;
    node* hh=head->next;
    
    tprr->prev=tpll;
    
    head->next=tpl;
    tpl->prev=head;
    tpr->next=hh;
    hh->prev=tpr;
    }
return head;


}
int main()
{
    
    cin>>n>>m;
    node* head;
    head=createlist(n);
    for(int j=0;j<m;j++)
    {
        int a,b;
        cin>>a>>b;

head=diao(head,a,a+b-1);
    }
    node* tmp=head->next;
    while(tmp!=nullptr)
    {
        cout<<tmp->idx<<" ";
        tmp=tmp->next;
    }
    return 0;
}
