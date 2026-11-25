#include <stdio.h>
#include <stdlib.h>
#define ElemType int

typedef struct _Node
{
    ElemType data;
    struct _Node *link;
}Node, *NodePtr;

// 创建新节点的函数
NodePtr creatNode(ElemType item)
{
    NodePtr p;
    p = (NodePtr)malloc(sizeof(Node)); // 分配节点空间
    p->data=item;
    p->link=NULL;
    
    // 以下内容需要你来补充
    // 填充节点数据
    //指针域填充为NULL
    return p;
}

// 创建新链表的函数
NodePtr CreatList()
{
    NodePtr head = creatNode(-1);
    return head;
}

// 增加新节点
NodePtr insert(NodePtr head, int pos, ElemType item)
{
	NodePtr p;
    NodePtr newn = creatNode(item);
	p = head;
    for (int i = 0; i < pos; i ++) p = p->link; // p指向链表中的第pos个节点
    // 以下内容需要你来完成
    p->link=newn;
    // 将new节点插入到p节点后面
    return head;
}

NodePtr search(NodePtr head, int pos)
{
    NodePtr p = head;
    for (int i = 0; i < pos; i ++) p = p->link; 
    printf("%d",p->data);
    
    // 以下内容需要你来补充
    // 将p指向第pos个节点并输出其data
    return head;
}

void display(NodePtr head)
{
    // 以下内容需要你来补充
    // 遍历整个数组，依次输出每个节点的data
    NodePtr p=head;
    while(p!=NULL)
    {
    	printf("%d",p->data);
    	p=p->link;
	}
    printf("\n");
}

int main()
{
    NodePtr head = CreatList();
    int op, a;
    ElemType b;
    while(scanf("%d", &op) != EOF)
    {
        switch (op)
        {
        case 1:
            scanf("%d%d", &a, &b);
            head = insert(head, a, b);
            break;
        case 2:
            scanf("%d", &a);
            head = search(head, a);
            break;
        }
    }
    display(head);

    return 0;
}
