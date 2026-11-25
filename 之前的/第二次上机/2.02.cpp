#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#define worldlen 55
#define tablelen 10005
typedef struct node
{
	char word[10005];
	int sum;
	struct node* next;
} node;
node* Node[tablelen];
char word[tablelen];
int getword(FILE *fp,char word[]);
int searchword(char word[]);
int insertnode(char word[]);
node* head=NULL;
int total=0;





int main()
{
	char filename[32];
	scanf("%s",filename);
	FILE* fp;
	if((fp=fopen(filename,"r"))==NULL)
	{
		printf("%s can't open!\n",filename);
		return -1;
	}
	while(getword(fp,word))
	{
		if(searchword(word)==-1)
		{
			printf("Memory is full!\n");
			return -1;
		}
	}
	node* p=head;
	
	while(p!=NULL)
	{
		printf("%s %d\n",p->word,p->sum);
		p=p->next;
	}
	return 0;
}


int getword(FILE *fp,char word[])
{
	int c,i=0;
	while(!isalpha(c=fgetc(fp)))
	if(c==EOF)
	return 0;
	word[i++]=tolower(c);
	while((c=fgetc(fp))!=EOF)
	{
		if(!isalpha(c))
		break;
		word[i++]=tolower(c);
	}
	word[i]='\0';
	return 1;
}
int searchword(char word[])
{
	node* p;
	p=head;
	while(p!=NULL)
	{
	
		
		if(strcmp(word,p->word)==0)
	{
			p->sum++;
		return 0;}
		else
		{
			p=p->next;
		}
		
	}
	return insertnode(word);
	
}
int insertnode(char word[])
{
	node* tmp;
	tmp=head;
	while(tmp!=NULL)
	{
		tmp=tmp->next;
	 } 
	 node* newnode=(node*)malloc(sizeof(node)
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 
	 );
	 if (newnode == NULL)
    return -1;
	 newnode->sum=1;
	 strcpy(newnode->word,word);
	 
	newnode->next = head;
    head = newnode;
    return 0;
	 
	
}



