// 53.2循环链表系统
/*[用户层 / 外部业务代码]
  │
  ├── 基础管理
  │    ├── initlist        ──> 无依赖
  │    └── getlength       ──> 无依赖
  │
  ├── 基础增删查
  │    ├── append          ──> 依赖标准库: malloc
  │    ├── insert          ──> 依赖: findprev (INS_BEFORE 模式)
  │    │                         INS_AFTER 模式 O(1)，无额外依赖
  │    ├── dele            ──> 依赖: findprev (DEL_SELF 模式)
  │    │                         DEL_NEXT 模式 O(1)，无额外依赖
  │    │                         DEL_PREV 模式内部单次遍历，无额外依赖
  │    └── findprev        ──> 无依赖 (static 内部函数)
  │
  ├── 遍历工具
  │    └── goover          ──> 无依赖
  │
  ├── 高级业务 (依赖用户自定义回调)
  │    ├── specialdel      ──> 依赖: 用户函数 f(), 标准库 free
  │    └── smartappend     ──> 依赖: 用户函数 cmp(), 标准库 malloc
  │          │
  │          └── insert    ──> 依赖: findprev (见上)
  │                               (若 smartappend 内部 insert 失败，
  │                                会 free(newnode))
  │
  └── 排序子系统 (指针交换法)
       └── sort            ──> 依赖: 用户函数 cmp(), 标准库 malloc/free
             │
             └── quicksort_elem_array (static 内部递归函数)
                   │
                   └── swap_elem_ptr (static 内部辅助)*/
/* dele() 的 mode */
#define DEL_SELF 0 /* 删除 elem 自己 */
#define DEL_NEXT 1 /* 删除 elem 的后继结点 */
#define DEL_PREV 2 /* 删除 elem 的前驱结点 */

/* insert() 的 mode */
#define INS_BEFORE 0 /* 在 elem 前插入 newnode */
#define INS_AFTER 1  /* 在 elem 后插入 newnode */
typedef struct _elemtype
{
    int _dummy; /* 占位字段，使用时请替换 */
} elemtype, *elemtypeptr;

/*
链表结点类型
elem : 指向数据元素
link : 指向下一个结点

在循环单链表中：
    若链表非空，则 tail->link == first
*/
typedef struct _node
{
    elemtypeptr elem;
    struct _node *link;
} node, *nodeptr;

/*
链表管理结构（循环单链表）

成员说明：
    first : 头结点指针
    tail  : 尾结点指针
    len   : 当前链表长度

结构不变式：
    1. 空表时：
         first == NULL
         tail  == NULL
         len   == 0
    2. 非空时：
         first != NULL
         tail  != NULL
         len   > 0
         tail->link == first
*/
typedef struct _list
{
    nodeptr first;
    nodeptr tail;
    int len;
} list, *listptr;

/*
函数名：initlist
功能：初始化一条循环单链表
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
    if (L == NULL)
        return;

    L->first = NULL;
    L->tail = NULL;
    L->len = 0;
}

/*
函数名：append
功能：把一个元素指针 ty 作为新结点追加到循环链表尾部
参数：
    L  —— 要操作的链表
    ty —— 指向一个 elemtype 的指针
返回值：
    成功：返回新结点指针
    失败：返回 NULL

用法：
    elemtypeptr e = (elemtypeptr)malloc(sizeof(elemtype));
    append(&A, e);

说明：
    1. 不管链表是否为空，都可以直接调用
    2. 时间复杂度为 O(1)
    3. 本函数只负责“把 ty 挂进链表结点”
       ty 本身通常由外部先 malloc 并赋值
    4. 追加后自动维护循环关系：
         若链表非空，则始终满足 tail->link == first
*/
nodeptr append(listptr L, elemtypeptr ty)
{
    nodeptr p;

    if (L == NULL || ty == NULL)
        return NULL;

    p = (nodeptr)malloc(sizeof(node));
    if (p == NULL)
        return NULL;

    p->elem = ty;

    if (L->first == NULL)
    {
        /* 空表：新结点既是头也是尾，并且指向自己 */
        p->link = p;
        L->first = p;
        L->tail = p;
    }
    else
    {
        /* 非空：尾插，并保持 tail->link == first */
        p->link = L->first;
        L->tail->link = p;
        L->tail = p;
    }

    L->len++;
    return p;
}
/* =========================================================
 * smartappend() 的 mode
 * ========================================================= */
#define SMART_FIRST 0 /* 插到第一个 >= ty 的位置前（重复值靠前） */
#define SMART_LAST  1 /* 插到最后一个 <= ty 的位置后（重复值靠后） */

/* =========================================================
 * 内部依赖：交换两个 elem 指针
 * ========================================================= */
static void swap_elem_ptr(elemtypeptr *a, elemtypeptr *b)
{
    elemtypeptr tmp;

    tmp = *a;
    *a = *b;
    *b = tmp;
}

/* =========================================================
 * 内部依赖：对 elem 指针数组做快速排序
 *
 * 参数：
 *   arr - elemtypeptr 数组
 *   left, right - 当前排序区间
 *   cmp - 比较函数，语义与 qsort 一致：
 *         < 0 : a < b
 *         = 0 : a == b
 *         > 0 : a > b
 *
 * 说明：
 *   这是 sort() 的内部辅助函数。
 * ========================================================= */
static void quicksort_elem_array(elemtypeptr arr[],
                                 int left,
                                 int right,
                                 int (*cmp)(elemtypeptr, elemtypeptr))
{
    int i, j;
    elemtypeptr pivot;

    if (left >= right)
        return;

    i = left;
    j = right;
    pivot = arr[left + (right - left) / 2];

    while (i <= j)
    {
        while (cmp(arr[i], pivot) < 0)
            ++i;

        while (cmp(arr[j], pivot) > 0)
            --j;

        if (i <= j)
        {
            swap_elem_ptr(&arr[i], &arr[j]);
            ++i;
            --j;
        }
    }

    if (left < j)
        quicksort_elem_array(arr, left, j, cmp);

    if (i < right)
        quicksort_elem_array(arr, i, right, cmp);
}

/* =========================================================
 * 函数名：sort
 * 功能：按 cmp 的规则，对循环单链表进行排序
 *
 * 参数：
 *   L   —— 要排序的循环链表
 *   cmp —— 比较函数，形式为
 *          int cmp(elemtypeptr a, elemtypeptr b)
 *
 * 返回值：
 *   成功：返回 1
 *   失败：返回 0
 *
 * 用法：
 *   int cmp_int(elemtypeptr a, elemtypeptr b)
 *   {
 *       if (a->_dummy < b->_dummy) return -1;
 *       if (a->_dummy > b->_dummy) return 1;
 *       return 0;
 *   }
 *
 *   sort(&A, cmp_int);
 *
 * 说明：
 *   1. 本函数适用于循环单链表。
 *   2. 为了简化实现，本函数不直接重接结点，
 *      而是：
 *         第一步：把每个结点中的 elem 指针取出来放入数组
 *         第二步：对数组做快速排序
 *         第三步：把排好序的 elem 指针写回原链表各结点
 *   3. 因此：
 *         - 链表的结点结构不变
 *         - first / tail 不变
 *         - tail->link == first 不变
 *   4. 排序完成后，从 first 开始走 len 个结点，
 *      其 elem 序列按 cmp 为“非降序”。
 *   5. 时间复杂度：
 *         平均 O(n log n)
 *      额外空间复杂度：
 *         O(n)
 *
 * 注意：
 *   1. 若 L 为 NULL 或 cmp 为 NULL，返回 0。
 *   2. 若链表长度为 0 或 1，直接视为成功，返回 1。
 * ========================================================= */
int sort(listptr L, int (*cmp)(elemtypeptr, elemtypeptr))
{
    int i, n;
    nodeptr p;
    elemtypeptr *buf;

    if (L == NULL || cmp == NULL)
        return 0;

    n = L->len;
    if (n <= 1)
        return 1;

    buf = (elemtypeptr *)malloc(sizeof(elemtypeptr) * n);
    if (buf == NULL)
        return 0;

    /* 取出链表中所有 elem 指针 */
    p = L->first;
    for (i = 0; i < n; ++i)
    {
        buf[i] = p->elem;
        p = p->link;
    }

    /* 快排 */
    quicksort_elem_array(buf, 0, n - 1, cmp);

    /* 写回原链表 */
    p = L->first;
    for (i = 0; i < n; ++i)
    {
        p->elem = buf[i];
        p = p->link;
    }

    free(buf);

    /* 兜底维护循环关系 */
    if (L->len > 0)
        L->tail->link = L->first;

    return 1;
}

/* =========================================================
 * 函数名：smartappend
 * 功能：
 *   向“已经有序”的循环单链表中插入一个新元素，
 *   插入后继续保持有序。
 *
 * 参数：
 *   L    —— 目标循环链表
 *   ty   —— 要插入的数据元素指针
 *   cmp  —— 比较函数，形式为
 *           int cmp(elemtypeptr a, elemtypeptr b)
 *   mode —— 插入策略：
 *           SMART_FIRST : 插到第一个 >= ty 的位置前
 *           SMART_LAST  : 插到最后一个 <= ty 的位置后
 *
 * 返回值：
 *   成功：返回新插入的结点指针
 *   失败：返回 NULL
 *
 * 用法：
 *   elemtypeptr e = (elemtypeptr)malloc(sizeof(elemtype));
 *   e->_dummy = 10;
 *
 *   smartappend(&A, e, cmp_int, SMART_LAST);
 *
 * 说明：
 *   1. 本函数会新建一个结点，把 ty 挂进去。
 *   2. 本函数依赖前提：
 *         调用前，L 必须已经按同一个 cmp 排好序。
 *   3. 两种 mode 的区别：
 *      - SMART_FIRST
 *          相当于 lower_bound
 *          新元素会插到“相等元素块”的最前面
 *      - SMART_LAST
 *          相当于 upper_bound
 *          新元素会插到“相等元素块”的最后面
 *   4. 本函数内部只负责“找位置”，真正接链调用已有的 insert()。
 *   5. 时间复杂度：O(n)
 *
 * 注意：
 *   1. 若 L / ty / cmp 任一为 NULL，则返回 NULL。
 *   2. 若链表当前不是有序的，则本函数不保证插入后仍有序。
 *   3. 若中途失败，只会释放新建的 node，不会释放 ty。
 * ========================================================= */
nodeptr smartappend(listptr L,
                    elemtypeptr ty,
                    int (*cmp)(elemtypeptr, elemtypeptr),
                    int mode)
{
    int i;
    nodeptr cur;
    nodeptr newnode;
    nodeptr ret;

    if (L == NULL || ty == NULL || cmp == NULL)
        return NULL;

    /* 先创建一个游离结点 */
    newnode = (nodeptr)malloc(sizeof(node));
    if (newnode == NULL)
        return NULL;

    newnode->elem = ty;
    newnode->link = NULL;

    /* 空表：直接作为首结点插入 */
    if (L->len == 0)
    {
        newnode->link = newnode;
        L->first = newnode;
        L->tail = newnode;
        L->len = 1;
        return newnode;
    }

    switch (mode)
    {
    case SMART_FIRST:
        /*
         * 找第一个满足：
         *   cmp(cur->elem, ty) >= 0
         * 的结点，插到它前面
         */
        cur = L->first;
        for (i = 0; i < L->len; ++i)
        {
            if (cmp(cur->elem, ty) >= 0)
            {
                ret = insert(L, cur, newnode, INS_BEFORE);
                if (ret == NULL)
                    free(newnode);
                return ret;
            }
            cur = cur->link;
        }

        /*
         * 若一圈走完都没找到，说明所有元素都 < ty
         * 直接尾插
         */
        ret = insert(L, L->tail, newnode, INS_AFTER);
        if (ret == NULL)
            free(newnode);
        return ret;

    case SMART_LAST:
        /*
         * 找第一个满足：
         *   cmp(cur->elem, ty) > 0
         * 的结点，插到它前面
         *
         * 这样就等价于：
         *   插到最后一个 <= ty 的元素后面
         */
        cur = L->first;
        for (i = 0; i < L->len; ++i)
        {
            if (cmp(cur->elem, ty) > 0)
            {
                ret = insert(L, cur, newnode, INS_BEFORE);
                if (ret == NULL)
                    free(newnode);
                return ret;
            }
            cur = cur->link;
        }

        /*
         * 若一圈走完都没找到，说明所有元素都 <= ty
         * 直接尾插
         */
        ret = insert(L, L->tail, newnode, INS_AFTER);
        if (ret == NULL)
            free(newnode);
        return ret;

    default:
        free(newnode);
        return NULL;
    }
}
/*
函数名：getlength
功能：返回链表当前长度
参数：
    L —— 要查询的链表
返回值：
    链表长度（int）
    若 L 为 NULL，则返回 0

用法：
    int n = getlength(&A);

说明：
    因为链表管理结构中维护了 len，
    所以这里不需要遍历链表，时间复杂度为 O(1)
*/
int getlength(listptr L)
{
    if (L == NULL)
        return 0;

    return L->len;
}

/*
函数名：specialdel
功能：
    按照判断函数 f 的标准，删除循环链表中所有“不符合要求”的结点

参数：
    L —— 要操作的链表
    f —— 判断函数，形式为 int f(elemtypeptr)
         若返回 1，表示该元素保留
         若返回 0，表示该元素删除

返回值：无

用法：
    int judge(elemtypeptr x)
    {
        return x != NULL;
    }
    specialdel(&A, judge);

说明：
    1. 本函数适用于循环单链表
    2. 会自动维护：
         first
         tail
         len
         以及循环关系 tail->link == first
    3. 被删除结点的 elem 和 node 都会被 free
    4. 删除后若链表为空，则：
         first = NULL
         tail  = NULL
         len   = 0
    5. 时间复杂度为 O(n)

注意：
    如果 elemtype 内部还包含你自己 malloc 的成员，
    那么在 free(q->elem) 之前，你应先释放 elem 内部成员；
    否则这里只会释放最外层 elem 结构体。
*/
void specialdel(listptr L, int (*f)(elemtypeptr))
{
    int count;
    nodeptr p, prev, next;

    if (L == NULL || f == NULL || L->len == 0)
        return;
    count = L->len;
    p = L->first;
    prev = L->tail;

    while (count-- > 0 && L->len > 0)
    {
        next = p->link;

        if (f(p->elem) == 0)
        {
            /* 只剩一个结点时，直接删空整表 */
            if (L->len == 1)
            {
                free(p->elem);
                free(p);
                L->first = NULL;
                L->tail = NULL;
                L->len = 0;
                return;
            }

            /* 摘链 */
            prev->link = next;

            if (p == L->first)
                L->first = next;

            if (p == L->tail)
                L->tail = prev;

            free(p->elem);
            free(p);
            L->len--;

            p = next;
        }
        else
        {
            prev = p;
            p = next;
        }
    }

    /* 再次兜底维护循环关系 */
    if (L->len > 0)
        L->tail->link = L->first;
}

/* =========================================================
 * 依赖函数：查找 target 的前驱结点
 *
 * API说明：
 *   在循环单链表 L 中，查找结点 target 的前驱结点并返回。
 *
 * 参数：
 *   L      - 目标循环链表
 *   target - 要查找前驱的结点
 *
 * 返回值：
 *   成功：返回 target 的前驱结点
 *   失败：返回 NULL（L为空 / target为空 / target不在L中）
 *
 * 说明：
 *   1. 对循环单链表来说，头结点 first 的前驱就是 tail。
 *   2. 若链表只有一个结点，且 target 就是该唯一结点，则返回该结点自身。
 *   3. 这是 dele() / insert() 的内部依赖函数。
 * ========================================================= */
static nodeptr findprev(listptr L, nodeptr target)
{
    int i;
    nodeptr p;

    if (L == NULL || L->len == 0 || target == NULL)
        return NULL;

    p = L->first;
    for (i = 0; i < L->len; ++i)
    {
        if (p->link == target)
            return p;
        p = p->link;
    }

    return NULL;
}

/* =========================================================
 * goover：从指定开始结点出发，遍历循环单链表一圈
 *
 * API说明：
 *   配合 while 使用，每次返回“本次遍历的下一个结点”。
 *   从 start 开始，恰好遍历一圈后返回 NULL。
 *
 * 调用约定：
 *   1. 第一次调用时，传入 cur = NULL；
 *   2. start 为本次遍历的起点；
 *   3. 之后每次把“上一次返回的结点”再次传入；
 *   4. 当再次准备回到 start 时，返回 NULL，表示一圈结束。
 *
 * 推荐用法：
 *   nodeptr p = NULL;
 *   nodeptr start = 某个开始结点;
 *   while ((p = goover(start, p)) != NULL)
 *   {
 *       // 使用 p
 *   }
 *
 * 参数：
 *   start - 遍历起点
 *   cur   - 当前结点；第一次调用传 NULL
 *
 * 返回值：
 *   第一次调用且 start 非空：返回 start
 *   非第一次调用：返回 cur 的后继
 *   若已经遍历一圈 / 参数非法：返回 NULL
 *
 * 注意：
 *   该函数默认 cur 必须是本函数上一次返回的结点，
 *   且与 start 属于同一个循环链表。
 * ========================================================= */
nodeptr goover(nodeptr start, nodeptr cur)
{
    if (start == NULL)
        return NULL;

    /* 第一次进入遍历，返回起点 */
    if (cur == NULL)
        return start;

    /* 若下一个结点又回到起点，说明已经走完一圈 */
    if (cur->link == start)
        return NULL;

    return cur->link;
}

/* =========================================================
 * dele：从循环单链表中“弹出”一个结点
 *
 * API说明：
 *   按 mode 指定的方式，从循环单链表 L 中删除一个结点，
 *   但不释放该结点，也不释放结点中的 elem。
 *   只是把该结点从链表里摘下来，并返回该结点指针。
 *
 * 参数：
 *   L    - 目标循环链表
 *   elem - 参考结点
 *   mode - 删除模式：
 *          DEL_SELF : 删除 elem 自己
 *          DEL_NEXT : 删除 elem 的后继结点
 *          DEL_PREV : 删除 elem 的前驱结点
 *
 * 返回值：
 *   成功：返回被弹出的结点指针
 *   失败：返回 NULL
 *
 * 说明：
 *   1. 支持把“单结点循环链表”删成空表。
 *   2. 删除后，被弹出的结点会被断链：returned_node->link = NULL。
 *   3. 若 elem 不属于 L，返回 NULL。
 *   4. 若 L 为空，返回 NULL。
 *
时间复杂度：
    DEL_SELF : O(n)（找 elem 的前驱）
    DEL_NEXT : O(1)
    DEL_PREV : O(n)（单次遍历）

 * ========================================================= */
nodeptr dele(listptr L, nodeptr elem, int mode)
{
    nodeptr target;      /* 真正要删除的结点 */
    nodeptr prev_target; /* target 的前驱，用于重新接链 */

    if (L == NULL || L->len == 0 || elem == NULL)
        return NULL;

    switch (mode)
    {
    case DEL_SELF:
        /* 找 elem 的前驱 */
        prev_target = findprev(L, elem);
        if (prev_target == NULL)
            return NULL;
        target = elem;
        break;

    case DEL_NEXT:
        /*
         * 不校验 elem 是否在 L 中，相信调用者。
         * 只需 elem 本身，O(1)。
         */
        target = elem->link;
        prev_target = elem;
        break;

    case DEL_PREV:
        {
            /*
             * 单次遍历：同时找 elem 的前驱（=target）
             * 以及 target 的前驱（=prev_target）。
             *
             * 遍历时维护两个指针：
             *   prev_p → p → ... → elem
             * 当 p->link == elem 时：
             *   target = p
             *   prev_target = prev_p
             */
            int i;
            nodeptr p = L->first;
            nodeptr prev_p = L->tail;  /* 循环链表：first 的前驱是 tail */

            target = NULL;

            for (i = 0; i < L->len; ++i)
            {
                if (p->link == elem)
                {
                    target = p;           /* elem 的前驱 = 待删除目标 */
                    prev_target = prev_p; /* target 的前驱 */
                    break;
                }
                prev_p = p;
                p = p->link;
            }

            if (target == NULL)
                return NULL;  /* elem 不在链表中 */
            break;
        }

    default:
        return NULL;
    }

    /* === 只有一个结点：允许删成空表 === */
    if (L->len == 1)
    {
        L->first = NULL;
        L->tail  = NULL;
        L->len   = 0;

        target->link = NULL;
        return target;
    }

    /* === 常规摘链 === */
    prev_target->link = target->link;

    if (target == L->first)
        L->first = target->link;

    if (target == L->tail)
        L->tail = prev_target;

    L->len--;

    /* 保持循环性质 */
    L->tail->link = L->first;

    /* 断开被弹出结点 */
    target->link = NULL;

    return target;
}

/* =========================================================
 * insert：向循环单链表中插入一个“已有结点”
 *
 * API说明：
 *   将外部传入的结点 newnode 插入到循环单链表 L 中，
 *   插入位置由 elem 和 mode 共同决定。
 *
 * 参数：
 *   L       - 目标循环链表
 *   elem    - 参考结点
 *   newnode - 要插入的结点
 *   mode    - 插入模式：
 *             INS_BEFORE : 插到 elem 前面
 *             INS_AFTER  : 插到 elem 后面
 *
 * 返回值：
 *   成功：返回插入后的结点 newnode
 *   失败：返回 NULL
 *
 * 说明：
 *   1. 本函数不申请内存，只负责把“已有结点”挂入链表。
 *   2. 要求 newnode 是“游离结点”：
 *        - 不应当仍挂在任何链表中；
 *        - 通常可传入 dele() 弹出的返回值。
 *   3. 若 L 为空，则忽略 elem，直接把 newnode 作为首个结点插入。
 *   4. 若 L 非空，则 elem 必须属于 L，否则返回 NULL。
 *
 * 时间复杂度：
 *   INS_AFTER  : O(1)
 *   INS_BEFORE : O(n)
 * ========================================================= */
nodeptr insert(listptr L, nodeptr elem, nodeptr newnode, int mode)
{
    nodeptr prev_elem;

    if (L == NULL || newnode == NULL)
        return NULL;

    /* === 空表插入：直接建成单结点循环链表 === */
    if (L->len == 0)
    {
        newnode->link = newnode;
        L->first = newnode;
        L->tail  = newnode;
        L->len   = 1;
        return newnode;
    }

    /* 非空表必须给出合法参考结点 */
    if (elem == NULL)
        return NULL;

    switch (mode)
    {
    case INS_AFTER:
        /*
         * INS_AFTER 只需 elem 本身和 elem->link，
         * 不需要找前驱，O(1)。
         */
        newnode->link = elem->link;
        elem->link = newnode;

        if (elem == L->tail)
            L->tail = newnode;

        L->len++;
        L->tail->link = L->first;
        return newnode;

    case INS_BEFORE:
        /*
         * INS_BEFORE 需要前驱来重新接链，
         * 调用 findprev 是必要的。
         */
        prev_elem = findprev(L, elem);
        if (prev_elem == NULL)
            return NULL;

        newnode->link = elem;
        prev_elem->link = newnode;

        if (elem == L->first)
            L->first = newnode;

        L->len++;
        L->tail->link = L->first;
        return newnode;

    default:
        return NULL;
    }
}
int cmp(elemtypeptr a, elemtypeptr b)
{
    /* 第一关键字：分数降序（b - a） */
    if (a->score < b->score) return  1;   /* a < b 时返回正数 = 降序 */
    if (a->score > b->score) return -1;

    /* 第二关键字：姓名升序 */
    return strcmp(a->name, b->name);
}