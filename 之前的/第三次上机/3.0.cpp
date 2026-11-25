//typedef int ElemType;
#define MAXSIZE 1000 //栈的最大长度
ElemType Stack[MAXSIZE];//栈，使用数组存储
int top = -1; //栈顶位置，-1表示栈空
void initStack()
{
top = -1;
}
int isEmpty()
{
return top == -1;
}
int isFull()
{
return top == MAXSIZE - 1;
}
void push(ElemType s[], ElmeType item)
{
if (isFull())
Error("Full Stack!");
else
s[++top] = item;
}
void Error(char s[])
{
puts(s);
exit(-1);
}
ElemType pop(ElemType s[])
{
if (isEmpty())
Error("Empty Stack !");
else
return s[top--];
}
