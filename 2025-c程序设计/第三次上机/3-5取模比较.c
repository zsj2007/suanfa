#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAXSIZE 100

typedef double DataType;

/* ========== 符号类型和运算符类型 ========== */
enum symbol { NUM, OP, EQ, OTHER };
enum oper  { EPT = 0, ADD, MIN, MUL, DIV, MOD, GT, LT, LEFT, RIGHT };

/* ========== 运算符优先级 ========== */
/* EPT=0, ADD=1, MIN=2, MUL=3, DIV=4, MOD=5, GT=6, LT=7, LEFT=8, RIGHT=9 */
int Pri[] = { -1, 1, 1, 2, 2, 2, 0, 0, 3, 3 };

/* ========== 符号值联合体 ========== */
union sym {
    DataType num;
    enum oper op;
};

/* ========== 数据栈 ========== */
DataType Num_stack[MAXSIZE];
int Ntop = -1;

/* ========== 运算符栈 ========== */
enum oper Op_stack[MAXSIZE];
int Otop = -1;

/* ========== 函数声明 ========== */
enum symbol getSym(union sym *item);
void operate(enum oper op);
void compute(enum oper op);
void pushNum(DataType num);
DataType popNum(void);
void pushOp(enum oper op);
enum oper popOp(void);
enum oper topOp(void);

/* ========== 数据栈操作 ========== */
void pushNum(DataType num) {
    if (Ntop == MAXSIZE - 1) {
        printf("Data stack is full!\n");
        exit(1);
    }
    Num_stack[++Ntop] = num;
}

DataType popNum(void) {
    if (Ntop == -1) {
        printf("Error in the expression!\n");
        exit(1);
    }
    return Num_stack[Ntop--];
}

/* ========== 运算符栈操作 ========== */
void pushOp(enum oper op) {
    if (Otop == MAXSIZE - 1) {
        printf("operator stack is full!\n");
        exit(1);
    }
    Op_stack[++Otop] = op;
}

enum oper popOp(void) {
    if (Otop != -1)
        return Op_stack[Otop--];
    return EPT;
}

enum oper topOp(void) {
    return Op_stack[Otop];
}

/* ========== 获取下一个符号（修改部分） ========== */
enum symbol getSym(union sym *item) {
    int c, n;
    while ((c = getchar()) != '=') {
        if (c >= '0' && c <= '9') {
            for (n = 0; c >= '0' && c <= '9'; c = getchar())
                n = n * 10 + c - '0';
            ungetc(c, stdin);
            item->num = n;
            return NUM;
        } else {
            switch (c) {
                case '+': item->op = ADD; return OP;
                case '-': item->op = MIN; return OP;
                case '*': item->op = MUL; return OP;
                case '/': item->op = DIV; return OP;
                /* ⭐ 新增：求余 */
                case '%': item->op = MOD; return OP;
                /* ⭐ 新增：大于 */
                case '>': item->op = GT;  return OP;
                /* ⭐ 新增：小于 */
                case '<': item->op = LT;  return OP;
                case '(': item->op = LEFT; return OP;
                case ')': item->op = RIGHT; return OP;
                case ' ': case '\t': case '\n': break;
                default: return OTHER;
            }
        }
    }
    return EQ;
}

/* ========== 运算符处理（修改部分） ========== */
void operate(enum oper op) {
    if (op != RIGHT) {
        /* Otop != -1 放在最前面防止段错误 */
        while (Otop != -1 && topOp() != LEFT && Pri[op] <= Pri[topOp()])
            compute(popOp());
        pushOp(op);
    } else {
        while (Otop != -1 && topOp() != LEFT)
            compute(popOp());
        if (Otop != -1) popOp();   /* 弹出左括号 */
    }
}

/* ========== 计算（修改部分） ========== */
void compute(enum oper op) {
    DataType tmp, b, a;
    switch (op) {
        case ADD:
            pushNum(popNum() + popNum());
            break;
        case MIN:
            tmp = popNum();
            pushNum(popNum() - tmp);
            break;
        case MUL:
            pushNum(popNum() * popNum());
            break;
        case DIV:
            tmp = popNum();
            pushNum(popNum() / tmp);
            break;
        /* ⭐ 新增：求余 */
        case MOD:
            b = popNum();
            a = popNum();
            /* 输入保证为正整数，强转 int 求余 */
            pushNum((DataType)((int)a % (int)b));
            break;
        /* ⭐ 新增：大于（返回 1.0 或 0.0） */
        case GT:
            b = popNum();
            a = popNum();
            pushNum(a > b ? 1.0 : 0.0);
            break;
        /* ⭐ 新增：小于（返回 1.0 或 0.0） */
        case LT:
            b = popNum();
            a = popNum();
            pushNum(a < b ? 1.0 : 0.0);
            break;
        default:
            break;
    }
}

/* ========== 主函数 ========== */
int main() {
    union sym item;
    enum symbol s;

    while ((s = getSym(&item)) != EQ) {
        if (s == NUM) {
            pushNum(item.num);
        } else if (s == OP) {
            operate(item.op);
        } else {
            printf("Error in the expression!\n");
            return 1;
        }
    }

    while (Otop >= 0)
        compute(popOp());

    if (Ntop == 0)
        printf("%.2f\n", popNum());
    else
        printf("Error in the expression!\n");

    return 0;
}

测试样例
测试 1：求余

输入：13 % 5 =
输出：3.00   （因为 13 ÷ 5 = 2 余 3）

测试 2：大于

输入：5 > 3 =
输出：1.00   （真）

测试 3：小于

输入：5 < 3 =
输出：0.00   （假）

测试 4：混合运算

输入：20 + 13 % 5 * 2 =
     = 20 + 3 * 2
     = 20 + 6
     = 26.00 ✅

测试 5：优先级验证

输入：5 > 3 + 1 =
解释：+ 优先级高于 >，先算 3+1=4
     → 5 > 4 → 1.00 ✅

新运算符处理规则速查
运算符	优先级	说明
%	2（同 * /）	求余，操作数强转为 int
>	0（最低）	大于，返回 1.0 / 0.0
<	0（最低）	小于，返回 1.0 / 0.0

想继续加 ==、!=、<=、>= 也是同样的套路——加枚举、加优先级、加 case 分支，三行搞定！😊
