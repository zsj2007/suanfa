#include<stdio.h>
#include<string.h>
#include<stdlib.h>
int matchBrackets(char* expr);
char expr[10008];
int n;
int main()
{
	scanf("%d",&n);
	getchar();
	for(int i=0;i<n;i++)
	{
	fgets(expr,10005,stdin);
	expr[strcspn(expr,"\n")]='\0';
	if(matchBrackets(expr))
	{
		printf("Y\n");
	}
	else
	{
		printf("N\n");
	}
}
	return 0;
 } 
 
  int matchBrackets(char* expr)
{
    char stack[10005];  
    int top = -1;
    int match = 1;
    
    for(int i = 0; expr[i] && match; i++)
    {
       
        if(expr[i] == '(') 
        {
            stack[++top] = expr[i];
        }
        if(expr[i]=='[')
        {
        	int tmp=top;
        	while(tmp>=0) 
        	{
        		if(stack[tmp]=='(')
        		{
				return 0;
        		break;}
        		tmp--;
			}
			 stack[++top] = expr[i];
		}
		if(expr[i]=='{')
        {
        	int tmp=top;
        	while(tmp>=0) 
        	{
        		if(stack[tmp]=='(')
        		{
				return 0;
        		break;}
        		tmp--;
			}
			int temp=top;
			while(temp>=0&&stack[temp]!=']') 
        	{
        		if(stack[temp]=='[')
        		{
				return 0;
        		break;}
        		temp--;
			}
			
			 stack[++top] = expr[i];
		}
        //ż
         if(expr[i] == ')' || expr[i] == ']' || 
                expr[i] == '}' )
        {
            if(top == -1)  // 
            {
                match = 0;
            }
            else
            {
                char left = stack[top--];  
                
                
                if(expr[i] == ')' && left != '(') match = 0;
                if(expr[i] == ']' && left != '[') match = 0;
                if(expr[i] == '}' && left != '{') match = 0;
                
            }
        }
    }
    
    if(top != -1)  
        match = 0;
    
    return match;
}

