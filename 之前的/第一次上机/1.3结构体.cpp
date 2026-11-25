#include<stdio.h>
#include<string.h>
#include<stdlib.h>
typedef struct 
{
	int num;
	char name[105];
	
}student;
student stu[10000];
int rise(const void*a,const void*b)
{
	student*a1=(student*)a;
	student*b1=(student*)b;
	if(strlen((*a1).name        )!=strlen((*b1).name        ))
	{
		return strlen((*a1).name)-strlen((*b1).name);
	}

		return strcmp((*a1).name, (*b1).name);
	
}
 
 int j; 
 
 int main()
{
	int i=0;
	while(fgets(stu[i].name,102,stdin)!=NULL)
	{
		stu[i].num=i+1;
		
		stu[i].name[strcspn(stu[i].name,"\n")]='\0';
		i++;
	}
	qsort(stu,i,sizeof(stu[0]),rise);
	for( int j=0;j<i;j++)
	{
		int a=(int)strlen(stu[j].name);
		printf("%d:%d:%s\n",stu[j].num,a,stu[j].name);
	}
	
	return 0;
}


//��麯���������ͣ����ѭ�������߼� 
