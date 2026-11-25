#include<stdio.h>
#include<stdlib.h>
typedef struct Node {
    int freq;
    char data;
    struct Node *left;   // ← 必须有指针
    struct Node *right;  // ← 必须有指针
} Node;
Node* heap[1000];

int n;
void swap(Node** a,Node** b); 
void shift_down(int i);
void shift_up(int i);
node* delete_min();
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
	while(n>1)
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
void swap(Node** a,Node** b)
{
	Node* tmp=*b;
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
{int m=n+1;
	while(m>=1)
	{
	heap[++n]->freq=i;
	
	if(heap[m/2]->freq>heap[m]->freq)
	{
		swap(&heap[i/2],&heap[i]);
		m=m/2;
	}
	else
	break;}
	
}
Node* delete_min()
{
	Node* tmp;
	tmp=heap[1];
	heap[1]=heap[n--];
	shift_down(1);
	return tmp; 
}
Node* create_node(int freq, char data) {
    Node* newnode = (Node*)malloc(sizeof(Node));
    newnode->freq = freq;
    newnode->data = data;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}
这个问题问得非常好！指针确实是 C 语言最难理解的部分之一。让我用图解 + 类比帮你彻底搞懂。

一、核心问题：副本 vs 原体
场景：合并果子（不需要指针）


堆里存值：
┌─────────────┐
│ heap[1]: 5  │
│ heap[2]: 9  │
│ heap[3]: 12 │
└─────────────┘

取出两个数：
int a = heap[1];  // a = 5（复制一份）
int b = heap[2];  // b = 9（复制一份）
int c = a + b;    // c = 14

放回堆：
heap[1] = 14;

? 没问题！因为我们只关心数值，不关心"谁是谁"
场景：哈夫曼树（需要指针）


目标：最后要形成这样的树

        z1:14
       /     \
     f:5     e:9

问题：z1 的 left 必须指向 f 节点，right 必须指向 e 节点
? 如果堆存的是值（你的原代码）：
c


Node heap[1000];  // 存的是节点本身

// 取出两个节点
Node a = heap[1];  // ← 复制了一份 f:5
Node b = heap[2];  // ← 复制了一份 e:9

// 创建父节点
Node* z1 = create_node(14);
z1->left = &a;     // ← 指向副本 a
z1->right = &b;    // ← 指向副本 b

// 函数结束前：
// z1->left 指向栈上的 a
// z1->right 指向栈上的 b

// 函数结束后：
// a 和 b 被销毁（栈内存自动回收）
// z1->left 和 z1->right 成为"悬空指针"！

// 后续遍历树时访问 z1->left → 程序崩溃！
图解：



栈内存（函数局部变量）        堆内存（malloc 分配）
┌─────────────────┐          ┌─────────────────┐
│ a (副本)        │          │ z1              │
│ freq: 5         │          │ freq: 14        │
│ data: 'f'       │          │ left: 0x7fff ───┼─→ 指向 a（栈）
└─────────────────          │ right: 0x7fff ──┼─→ 指向 b（栈）
     ↑                       └─────────────────┘
     │ 函数结束后
     ↓ 被销毁
   ? 无效！

z1->left 成了"断掉的线"
? 如果堆存的是指针：
c


Node* heap[1000];  // 存的是节点地址

// 取出两个节点
Node* a = heap[1];  // ← a 是指针，指向堆上的 f:5
Node* b = heap[2];  // ← b 是指针，指向堆上的 e:9

// 创建父节点
Node* z1 = create_node(14);
z1->left = a;       // ← z1->left 和 a 指向同一个节点
z1->right = b;      // ← z1->right 和 b 指向同一个节点

// 函数结束后：
// a 和 b 本身是局部变量，会被销毁
// 但它们指向的节点在堆上，不会被销毁！
// z1->left 和 z1->right 仍然有效！
图解：



堆内存（malloc 分配，不会自动销毁）
┌─────────────────┐
│ Node f:5        │ ← heap[1] 指向这里
│ freq: 5         │   a 也指向这里
│ data: 'f'       │   z1->left 也指向这里
└─────────────────┘
       ↑
       │ 多个指针指向同一个节点
       │
┌─────────────────┐
│ Node e:9        │ ← heap[2] 指向这里
│ freq: 9         │   b 也指向这里
│ data: 'e'       │   z1->right 也指向这里
└─────────────────┘
       ↑
       │
┌─────────────────┐
│ Node z1:14      │
│ freq: 14        │
│ left: ──────────┼─→ Node f:5
│ right: ─────────┼─→ Node e:9
└─────────────────┘

? 所有指针都有效！树结构完整！
二、生活类比
场景：班级点名
? 存值 = 抄名字


老师让班长记录迟到同学：

班长抄写：
┌─────────────┐
│ 张三        │  ← 抄了一份名字
│ 李四        │  ← 抄了一份名字
└─────────────

问题：如果张三转学了，班长的本子上还是"张三"
      但实际这个人已经不在班里了！
? 存指针 = 记学号


老师让班长记录迟到同学：

班长记录：
┌─────────────┐
│ 学号 001    │  ← 指向学籍档案里的张三
│ 学号 002    │  ← 指向学籍档案里的李四
└─────────────┘

好处：无论张三在哪里，通过学号 001 总能找到他
      学籍档案不会消失
三、哈夫曼树的特殊需求
关键：节点会被多次引用


构建过程：

第1次合并：f:5 + e:9 → z1:14
第2次合并：c:12 + b:13 → z2:25
第3次合并：z1:14 + d:16 → z3:30
第4次合并：z2:25 + z3:30 → z4:55
第5次合并：a:45 + z4:55 → z5:100 (根)

最终树：
              z5:100
             /      \
          a:45      z4:55
                   /      \
               z2:25      z3:30
                         /      \
                     z1:14      d:16
                    /     \
                  f:5     e:9

问题：z1:14 这个节点
      - 第1次合并时被创建
      - 第3次合并时被用作 z3 的左孩子
      - 最后遍历时还要通过它找到 f 和 e

如果存值：z1 在每次合并时都被复制，树结构断裂
如果存指针：z1 始终在堆上，所有引用都有效
四、一句话总结


场景	存值还是存指针	原因
合并果子	存值	只关心数值，不关心"谁是谁"
哈夫曼树	存指针	节点要被多次引用，树结构不能断
核心区别：

存值 = 每次都是复制一份，原体和副本没关系
存指针 = 多个变量指向同一个东西，改一处全生效

