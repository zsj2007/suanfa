/*[用户层 / 外部业务代码]
  │
  ├── 基础管理
  │    ├── initlist
  │    ├── getlength
  │    ├── printlist     ──> 依赖标准库: printf
  │    └── freelist      ──> 依赖标准库: free
  │
  ├── 基础增删查
  │    ├── append        ──> 依赖标准库: malloc
  │    ├── insert        ──> 依赖标准库: malloc
  │    ├── dele          ──> 依赖标准库: free
  │    └── findprev
  │
  ├── 高级业务 (依赖用户自定义回调)
  │    ├── specialdel    ──> 依赖: 用户函数 f(), 标准库 free
  │    └── smartappend   ──> 依赖: 用户函数 cmp(), 标准库 malloc
  │
  └── 排序子系统
       └── sort          ──> 依赖: 用户函数 cmp()
             │
             └── mergesort_nodes (内部静态函数，递归调用)
                   ├── split (内部静态函数，寻找中点断开)
                   └── merge (内部静态函数，合并有序链表)
                         └── 依赖: 用户函数 cmp()*/

typedef struct _elemtype
{
    //.....;
    ;
} elemtype, *elemtypeptr;

/* 链表结点类型 */
typedef struct _node
{
    elemtypeptr elem;   /* 指向数据元素 */
    struct _node *link; /* 指向下一个结点 */
} node, *nodeptr;

/* 链表管理结构
   first：头指针
   tail ：尾指针
   len  ：当前链表长度
*/
typedef struct _list
{
    nodeptr first;
    nodeptr tail;
    int len;
} list, *listptr;

/*
函数名：initlist
功能：初始化一条链表
参数：
    L —— 指向链表管理结构的指针
返回值：无
用法：
    list A;
    initlist(&A);
说明：
    使用任何链表之前都应先初始化。
    初始化后：
        A.first = NULL
        A.tail  = NULL
        A.len   = 0
*/
void initlist(listptr L)
{
    L->first = NULL;
    L->tail = NULL;
    L->len = 0;
}

/*
函数名：append
功能：把一个元素指针 ty 作为新结点追加到链表尾部
参数：
    L  —— 要操作的链表
    ty —— 指向一个 elemtype 的指针
返回值：
    成功：返回新结点指针
    失败：返回 NULL
用法：
    elemtypeptr e = (elemtypeptr)malloc(sizeof(elemtype));
    e->mode = 0;
    e->number = 1;
    e->time = 10;
    append(&A, e);

说明：
    1. 这个函数已经合并了原来的 create 和 addcreate
    2. 不管链表是否为空，都可以直接调用
    3. 时间复杂度为 O(1)
    4. 本函数只负责“把 ty 挂进链表结点”
       ty 本身通常由外部先 malloc 并赋值
*/
nodeptr append(listptr L, elemtypeptr ty)
{
    nodeptr p;

    p = (nodeptr)malloc(sizeof(node));
    if (p == NULL)
        return NULL;

    p->elem = ty;
    p->link = NULL;

    if (L->first == NULL)
    {
        L->first = p;
        L->tail = p;
    }
    else
    {
        L->tail->link = p;
        L->tail = p;
    }

    L->len++;
    return p;
}
/*
 * Insert one element into an already sorted singly linked list.
 *
 * Ordering rule:
 *   cmp(a, b) < 0  => a should appear before b
 *   cmp(a, b) == 0 => a and b are equivalent in ordering
 *   cmp(a, b) > 0  => a should appear after b
 *
 * Precondition:
 *   The list must already be sorted according to the same cmp.
 *
 * mode:
 *   0 => insert at the first legal position
 *        (before the first node x such that cmp(x->elem, ty) >= 0)
 *   1 => insert at the last legal position
 *        (after the last node x such that cmp(x->elem, ty) <= 0)
 *
 * Return:
 *   Pointer to the newly inserted node on success, or NULL on failure.
 *
 * Complexity:
 *   Time  O(n)
 *   Space O(1)
 */
nodeptr smartappend(listptr L,
                    elemtypeptr ty,
                    int (*cmp)(const elemtype *, const elemtype *),
                    int mode)
{
    nodeptr cur, prev, s;

    if (L == NULL || ty == NULL || cmp == NULL)
        return NULL;

    if (mode != 0 && mode != 1)
        return NULL;

    s = (nodeptr)malloc(sizeof(node));
    if (s == NULL)
        return NULL;

    /* 沿用你原来的存储方式：结点直接保存 ty */
    s->elem = ty;
    s->link = NULL;

    /* 空链表 */
    if (L->first == NULL) {
        L->first = s;
        L->tail  = s;
        L->len++;
        return s;
    }

    prev = NULL;
    cur  = L->first;

    if (mode == 0) {
        /* 第一个合法位置：跳过所有严格小于 ty 的结点 */
        while (cur != NULL && cmp(cur->elem, ty) < 0) {
            prev = cur;
            cur = cur->link;
        }
    } else {
        /* 最后一个合法位置：跳过所有小于等于 ty 的结点 */
        while (cur != NULL && cmp(cur->elem, ty) <= 0) {
            prev = cur;
            cur = cur->link;
        }
    }

    if (prev == NULL) {
        /* 插到表头 */
        s->link = L->first;
        L->first = s;
    } else {
        /* 插到 prev 和 cur 之间；若 cur==NULL 则为尾插 */
        s->link = cur;
        prev->link = s;

        if (cur == NULL)
            L->tail = s;
    }

    L->len++;
    return s;
}
/*
函数名：getlength
功能：返回链表当前长度
参数：
    L —— 要查询的链表
返回值：
    链表长度（int）
用法：
    int n = getlength(&A);

说明：
    因为链表管理结构中维护了 len，
    所以这里不需要遍历链表，时间复杂度为 O(1)
*/
int getlength(listptr L)
{
    return L->len;
}

/*
函数名：specialdel
功能：
    按照判断函数 f 的标准，删除链表中所有“不符合要求”的结点
参数：
    L —— 要操作的链表
    f —— 判断函数，形式为 int f(elemtypeptr)
         若返回 1，表示该元素保留
         若返回 0，表示该元素删除
返回值：无
用法：
    int judge(elemtypeptr x)
    {
        return x->time >= 0;
    }

    specialdel(&A, judge);

说明：
    1. 这个函数会自动维护：
        - 头指针 first
        - 尾指针 tail
        - 长度 len
    2. 被删除结点的 elem 和 node 都会被 free
    3. 删除后若链表为空，则：
        first = NULL
        tail  = NULL
        len   = 0
*/
void specialdel(listptr L, int (*f)(elemtypeptr))
{
    nodeptr p, q, prev;

    p = L->first;
    prev = NULL;

    while (p != NULL)
    {
        if (f(p->elem) == 0)
        {
            q = p;

            if (prev == NULL)
            {
                L->first = p->link;
                p = L->first;
            }
            else
            {
                prev->link = p->link;
                p = prev->link;
            }

            if (q == L->tail)
                L->tail = prev;

            free(q->elem);
            free(q);
            L->len--;
        }
        else
        {
            prev = p;
            p = p->link;
        }
    }

    if (L->first == NULL)
        L->tail = NULL;
}

/*
函数名：freelist
功能：释放整条链表的所有结点和元素
参数：
    L —— 要释放的链表
返回值：无
用法：
    freelist(&A);

说明：
    1. 会把整条链表所有 node 和 elem 都释放掉
    2. 释放完成后，这条链表会重新变成空链表
    3. 程序结束前，或者某条链表不再使用时，建议调用
*/
void freelist(listptr L)
{
    nodeptr p, q;

    p = L->first;
    while (p != NULL)
    {
        q = p;
        p = p->link;
        free(q->elem);
        free(q);
    }

    L->first = NULL;
    L->tail = NULL;
    L->len = 0;
}

/*
函数名：printlist
功能：打印链表内容，便于调试观察
参数：
    L —— 要打印的链表
返回值：无
用法：
    printlist(&A);

说明：
    这不是必须函数，只是调试时很有用
*/
void printlist(listptr L)
{
    nodeptr p;

    p = L->first;
    printf("len = %d\n", L->len);

    while (p != NULL)
    {
        printf("mode=%d number=%d time=%d\n",
               p->elem->mode,
               p->elem->number,
               p->elem->time);
        p = p->link;
    }
}
/*
函数名：dele
功能：
    删除链表 L 中与结点 p 相关的某个结点
参数：
    L    —— 要操作的链表
    p    —— 参照结点，要求 p 必须是 L 中的某个结点
    mode —— 删除模式
            mode = 0：删除 p 自己
            mode = 1：删除 p 前面的结点
            mode = 2：删除 p 后面的结点
返回值：
    成功：返回 0
    失败：返回 -1
用法：
    dele(&A, p, 0);   // 删除 p
    dele(&A, p, 1);   // 删除 p 的前驱
    dele(&A, p, 2);   // 删除 p 的后继

说明：
    1. 会自动维护：
        - first
        - tail
        - len
    2. 被删除结点的 elem 和 node 都会被 free
    3. 若 p 不在 L 中，返回 -1
    4. 若要求删前驱但 p 没有前驱，返回 -1
    5. 若要求删后继但 p 没有后继，返回 -1
    6. 若 L 为空、L 为 NULL、p 为 NULL、mode 非法，也返回 -1
时间复杂度：
    O(n)
*/
int dele(listptr L, nodeptr p, int mode)
{
    nodeptr cur, prev, prevprev, target;

    if (L == NULL || p == NULL || L->first == NULL)
        return -1;

    switch (mode)
    {
    case 0: /* 删除自己 */
        cur = L->first;
        prev = NULL;

        while (cur != NULL && cur != p)
        {
            prev = cur;
            cur = cur->link;
        }

        if (cur == NULL) /* p 不在链表中 */
            return -1;

        if (prev == NULL) /* 删除首结点 */
            L->first = cur->link;
        else
            prev->link = cur->link;

        if (cur == L->tail)
            L->tail = prev;

        free(cur->elem);
        free(cur);
        L->len--;

        if (L->first == NULL)
            L->tail = NULL;

        return 0;

    case 1: /* 删除前面的结点 */
        cur = L->first;
        prev = NULL;
        prevprev = NULL;

        while (cur != NULL && cur != p)
        {
            prevprev = prev;
            prev = cur;
            cur = cur->link;
        }

        if (cur == NULL) /* p 不在链表中 */
            return -1;

        if (prev == NULL) /* p 是首结点，没有前驱 */
            return -1;

        target = prev;

        if (prevprev == NULL) /* 删除的是首结点 */
            L->first = cur;
        else
            prevprev->link = cur;

        free(target->elem);
        free(target);
        L->len--;

        return 0;

    case 2: /* 删除后面的结点 */
        cur = L->first;

        while (cur != NULL && cur != p)
            cur = cur->link;

        if (cur == NULL) /* p 不在链表中 */
            return -1;

        if (cur->link == NULL) /* p 是尾结点，没有后继 */
            return -1;

        target = cur->link;
        cur->link = target->link;

        if (target == L->tail)
            L->tail = cur;

        free(target->elem);
        free(target);
        L->len--;

        return 0;

    default:
        return -1;
    }
}
/* =========================================================
 * insert：向单链表中插入一个“新结点”
 *
 * 功能：
 *   1. 若链表非空：
 *      - mode = -1：在结点 p 前面插入新结点
 *      - mode =  1：在结点 p 后面插入新结点
 *   2. 若链表为空：
 *      - 忽略 p 和 mode
 *      - 直接把 q 挂成链表的第一个结点
 *
 * 参数：
 *   L    —— 要操作的链表
 *   p    —— 参照结点
 *           非空表时：要求 p 必须是 L 中某个结点
 *           空表时：允许为 NULL，函数会忽略它
 *   q    —— 已由外部申请并赋值好的 elemtypeptr
 *   mode —— 插入模式
 *           mode = -1：插到 p 前面
 *           mode =  1：插到 p 后面
 *           空表时：该参数被忽略
 *
 * 返回值：
 *   成功：返回 0
 *   失败：返回 -1
 *
 * 说明：
 *   1. q 由外部申请；本函数只负责申请 node 并把 q 挂进去
 *   2. 会自动维护：
 *        - first
 *        - tail
 *        - len
 *   3. 空表时支持“兜底插入”：
 *        - 不要求 p 合法
 *        - 不要求 mode 合法
 *   4. 非空表时：
 *        - 若 p 不在 L 中，返回 -1
 *        - 若 mode 非法，返回 -1
 *   5. 若 L 为 NULL、q 为 NULL，返回 -1
 *   6. 若 malloc 新结点失败，返回 -1
 *
 * 时间复杂度：
 *   空表插入：O(1)
 *   非空表插入：O(n)
 * ========================================================= */
int insert(listptr L, nodeptr p, elemtypeptr q, int mode)
{
    nodeptr cur, prev, newnode;

    if (L == NULL || q == NULL)
        return -1;

    /* 空表：直接创建首结点，忽略 p 和 mode */
    if (L->len == 0)
    {
        newnode = (nodeptr)malloc(sizeof(node));
        if (newnode == NULL)
            return -1;

        newnode->elem = q;
        newnode->link = NULL;

        L->first = newnode;
        L->tail  = newnode;
        L->len   = 1;

        return 0;
    }

    /* 非空表时，p 必须有效 */
    if (p == NULL)
        return -1;

    if (mode == 1) /* 插到后面 */
    {
        cur = L->first;
        while (cur != NULL && cur != p)
            cur = cur->link;

        if (cur == NULL) /* p 不在链表中 */
            return -1;

        newnode = (nodeptr)malloc(sizeof(node));
        if (newnode == NULL)
            return -1;

        newnode->elem = q;
        newnode->link = p->link;
        p->link = newnode;

        if (L->tail == p)
            L->tail = newnode;

        L->len++;
        return 0;
    }
    else if (mode == -1) /* 插到前面 */
    {
        cur = L->first;
        prev = NULL;

        while (cur != NULL && cur != p)
        {
            prev = cur;
            cur = cur->link;
        }

        if (cur == NULL) /* p 不在链表中 */
            return -1;

        newnode = (nodeptr)malloc(sizeof(node));
        if (newnode == NULL)
            return -1;

        newnode->elem = q;
        newnode->link = p;

        if (prev == NULL) /* p 原本是首结点 */
            L->first = newnode;
        else
            prev->link = newnode;

        L->len++;
        return 0;
    }
    else
    {
        return -1;
    }
}
/* =========================================================
 * 内部辅助函数声明（仅供本文件使用）
 * ========================================================= */
static nodeptr split(nodeptr head);
static nodeptr merge(nodeptr a, nodeptr b, int (*cmp)(const elemtype *, const elemtype *));
static nodeptr mergesort_nodes(nodeptr head, int (*cmp)(const elemtype *, const elemtype *));

/* =========================================================
 * 函数名：findprev
 * 功能：
 *   在链表 L 中查找结点 p 的前驱结点。
 *
 * 参数：
 *   L    [in]  链表管理结构指针，不能为空。
 *   p    [in]  目标结点指针，不能为空。
 *   prev [out] 输出参数：
 *              - 若 p 有前驱，则 *prev 指向 p 的前驱结点；
 *              - 若 p 是首结点，则 *prev 置为 NULL；
 *              - 若查找失败，则函数返回 -1，并将 *prev 置为 NULL。
 *
 * 返回值：
 *   0   查找成功（注意：p 为首结点也算成功，此时前驱为 NULL）
 *  -1   查找失败，失败原因包括：
 *       1) L == NULL
 *       2) p == NULL
 *       3) prev == NULL
 *       4) 链表为空
 *       5) p 不在链表 L 中
 *
 * 时间复杂度：
 *   O(n)
 *
 * 空间复杂度：
 *   O(1)
 * ========================================================= */
int findprev(listptr L, nodeptr p, nodeptr *prev)
{
    nodeptr cur;

    if (L == NULL || p == NULL || prev == NULL)
        return -1;

    *prev = NULL;

    if (L->first == NULL)
        return -1;

    /* p 就是首结点：查找成功，但前驱为空 */
    if (L->first == p)
        return 0;

    cur = L->first;
    while (cur->link != NULL && cur->link != p)
        cur = cur->link;

    if (cur->link == p)
    {
        *prev = cur;
        return 0;
    }

    /* 走到这里说明 p 不在链表中 */
    return -1;
}

/* =========================================================
 * 函数名：sort
 * 功能：
 *   按比较函数 cmp 对链表 L 做“原地稳定排序”。
 *
 * 设计说明：
 *   1) 接口风格仿照 qsort：
 *        cmp(a, b) < 0  => a 应排在 b 前面
 *        cmp(a, b) = 0  => a 与 b 视为相等
 *        cmp(a, b) > 0  => b 应排在 a 前面
 *
 *   2) 由于底层是单链表，不适合直接套用快速排序；
 *      本函数内部采用“归并排序”实现。
 *
 *   3) 排序时不会拷贝 elem 数据本身，只会重连结点的 link 指针。
 *
 *   4) 本排序是“稳定排序”：
 *      若 cmp(x, y) == 0，则原来排在前面的结点，排序后仍排在前面。
 *
 * 参数：
 *   L   [in,out] 待排序链表，不能为空。
 *   cmp [in]     比较函数，不能为空。
 *
 *                注意：
 *                传给 cmp 的两个参数，实际都是“elemtype 对象地址”。
 *                因此比较函数通常写成：
 *
 *                int cmp_xxx(const void *a, const void *b)
 *                {
 *                    const elemtype *ea = (const elemtype *)a;
 *                    const elemtype *eb = (const elemtype *)b;
 *                    // 根据 ea、eb 的字段比较大小
 *                }
 *
 * 返回值：
 *   0   排序成功
 *  -1   参数非法（L == NULL 或 cmp == NULL）
 *
 * 排序后保证：
 *   1) L->first 被更新为新表头
 *   2) L->tail  被更新为新表尾
 *   3) L->len   不变
 *
 * 时间复杂度：
 *   O(n log n)
 *
 * 额外空间复杂度：
 *   O(log n)   （递归调用栈）
 * ========================================================= */
int sort(listptr L, int (*cmp)(const elemtype *, const elemtype *))
{
    nodeptr cur;

    if (L == NULL || cmp == NULL)
        return -1;

    if (L->first == NULL)
    {
        L->tail = NULL;
        return 0;
    }

    if (L->first->link == NULL)
    {
        L->tail = L->first;
        return 0;
    }

    L->first = mergesort_nodes(L->first, cmp);

    /* 重新维护 tail */
    cur = L->first;
    while (cur->link != NULL)
        cur = cur->link;
    L->tail = cur;

    return 0;
}

/* =========================================================
 * 以下为 sort 的内部辅助函数
 * ========================================================= */

/* 将链表从中间断开，返回后半段表头 */
static nodeptr split(nodeptr head)
{
    nodeptr slow, fast, mid;

    if (head == NULL || head->link == NULL)
        return NULL;

    slow = head;
    fast = head->link;

    while (fast != NULL && fast->link != NULL)
    {
        slow = slow->link;
        fast = fast->link->link;
    }

    mid = slow->link;
    slow->link = NULL;

    return mid;
}

/* 合并两个有序链表，返回合并后的表头
   这里使用 <= 0，以保证排序稳定性 */
static nodeptr merge(nodeptr a, nodeptr b, int (*cmp)(const elemtype *, const elemtype *))
{
    node dummy;
    nodeptr tail;

    dummy.link = NULL;
    tail = &dummy;

    while (a != NULL && b != NULL)
    {
        /* 现在可以直接传 a->elem 和 b->elem，类型完美匹配 */
        if (cmp(a->elem, b->elem) <= 0)
        {
            tail->link = a;
            a = a->link;
        }
        else
        {
            tail->link = b;
            b = b->link;
        }
        tail = tail->link;
    }

    if (a != NULL)
        tail->link = a;
    else
        tail->link = b;

    return dummy.link;
}

/* 对以 head 为表头的单链表做归并排序，返回排序后的表头 */
static nodeptr mergesort_nodes(nodeptr head, int (*cmp)(const elemtype *, const elemtype *))
{
    nodeptr mid;
    nodeptr left;
    nodeptr right;

    if (head == NULL || head->link == NULL)
        return head;

    mid = split(head); // 沿用原有的 split 函数

    left = mergesort_nodes(head, cmp);
    right = mergesort_nodes(mid, cmp);

    return merge(left, right, cmp);
}

/*
 * 比较规则：
 * 返回 <0 : a 应该排在 b 前面
 * 返回  0 : a 和 b 排序地位相等
 * 返回 >0 : a 应该排在 b 后面
 */
int cmp(const elemtype *a, const elemtype *b)
{
    /* --- 优先级 1：比较等级（整数） --- */
    /* 我们希望降序，即 level 大的排前面 */
    if (a->level > b->level) {
        return -1;  // a的等级大，a排前面
    }
    if (a->level < b->level) {
        return 1;   // b的等级大，b排前面（a排后面）
    }

    /* --- 优先级 2：如果等级相等，比较名字（字符串） --- */
    /* 我们希望升序，即字典序靠前的排前面 */
    /* strcmp 本身就是：如果 a<b 返回负数，正好符合我们的要求 */
    return strcmp(a->name, b->name);
}