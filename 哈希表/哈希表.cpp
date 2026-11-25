#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 14303
typedef struct table{
	char word[1505];

	struct table* next;
}table; 
table* wordtable[MAX];
int n;
int count;
char temp[1505];
unsigned long BKDRHash(char *str) {
    unsigned long hash = 0;
    unsigned long seed = 131;  // 或 131, 13331, 31, 37...
    
    while (*str) {
        hash = hash * seed + (*str++);
    }
    
    return hash;
}
int main()
{
	scanf("%d",&n);
	int i;
	for(i=0;i<n;i++)
	{
		scanf("%s",temp);
	unsigned long tmp;
	tmp=BKDRHash(temp)%MAX;
	table* p=wordtable[tmp];
	table* r=NULL;//此时这俩都是NULL，不能next；要么malloc一个合法内存，要么让它等于一个合法指针 
	
	if(p==NULL)
	{
		table* a=(table*)malloc(sizeof(table));
		strcpy(a->word,temp);
		
		a->next=NULL;
	 wordtable[tmp] = a;
		count++;
	}
	else
	{
	while(p!=NULL&&strcmp(p->word,temp)!=0)
	{
		  r = p;        // ? r 跟在 p 后面
    p = p->next;
		}
		if(p!=NULL)
		{
			continue;
			}
			else
			{
				table* a=(table*)malloc(sizeof(table));
		strcpy(a->word,temp);
	
		a->next=NULL;
		r->next=a;
		count++;
				}	
	}
	
	}
	printf("%d",count);
	return 0;
}
