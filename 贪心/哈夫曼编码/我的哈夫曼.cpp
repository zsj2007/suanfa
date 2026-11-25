#include<stdio.h>
#include<stdlib.h>
typedef struct Node {
    int freq;
    char data;
    struct Node *left;   // ← 必须有指针
    struct Node *right;  // ← 必须有指针
} Node;
Node heap[1000];

int n;
void swap(Node* a,Node* b); 
void shift_down(int i);
void shift_up(int i);
node delete_min();
Node* create_node(int i) ;
Node* head;
int main()
{
	scanf("%d",&n);
	int i;
	for(i=1;i<=n;i++)
	{
		scanf("%d %c",&heap[i].freg,&heap[i].data);
	}
	for(i=n/2;i>=1;i--)
	{
		shift_down(i);
	}
	while(n>=1)
	{
	
	int temp;
	Node a=delete_min();
	Node b=delete_min();
	temp=a.freg+b.freq;
	Node* newnode=create_node(temp);
	newnode->left=&a;
	newnode->right=&b;
	shift_up(temp);
}
	
	
}
void swap(Node* a,Node* b)
{
	Node tmp=*b;
	*b=*a;
	*a=tmp;
}
void shift_down(int i)
{
	while(i<=n)
	{
		int j=2*i;
		if(j+1<=n&&heap[j+1].freq<heap[j].freq)
		j++;
		if(heap[i].freq>heap[j].freq)
		swap(&heap[i],&heap[j]);
		i=j;
	}
}
void shift_up(int i)
{
	while(i>=1)
	{
	heap[++n].freq=i;
	if(heap[i/2].freq>heap[i].freq)
	{
		swap(&heap[i/2],&heap[i]);
		i=i/2;
	}
	else
	break;}
	
}
Node delete_min()
{
	Node tmp;
	tmp=heap[1];
	heap[1]=heap[n--];
	shift_down(1);
	return tmp; 
}
Node* create_node(int i)
{
	Node* newnode=(Node*)malloc(sizeof(Node));
	newnode->freq=i;
	newnode->data='0';
	return newnode;
}
