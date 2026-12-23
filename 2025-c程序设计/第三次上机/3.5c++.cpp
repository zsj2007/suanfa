#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAXSIZE 100

typedef double DataType;   // 题目要求 double，课件里是 int，这里改成 double

/* 符号类型和运算符类型 */
enum symbol { NUM, OP, EQ, OTHER };
enum oper  { EPT = 0, ADD, MIN, MUL, DIV, LEFT, RIGHT };

/* 运算符优先级 */
int Pri[] = { -1, 0, 0, 1, 1, 2, 2 };

/* 符号值联合体 */
union sym {
    DataType num;
    enum oper op;
};

/* 数据栈 */
DataType Num_stack[MAXSIZE];
int Ntop = -1;

/* 运算符栈 */
enum oper Op_stack[MAXSIZE];
int Otop = -1;

/* 函数声明 */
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

/* ========== 获取下一个符号 ========== */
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
                case '(': item->op = LEFT; return OP;
                case ')': item->op = RIGHT; return OP;
                case ' ': case '\t': case '\n': break;
                default: return OTHER;
            }
        }
    }
    return EQ;
}

/* ========== 运算符处理 ========== */
void operate(enum oper op) {
    if (op != RIGHT) {
        /* ⭐ 先判 Otop != -1，短路保护，再取 topOp() */
        while (Otop != -1 && topOp() != LEFT && Pri[op] <= Pri[topOp()])
            compute(popOp());
        pushOp(op);
    } else {
        /* ⭐ 同样：先判 Otop != -1 再取 topOp() */
        while (Otop != -1 && topOp() != LEFT)
            compute(popOp());
        if (Otop != -1) popOp();   /* 弹出左括号 */
    }
}

/* ========== 计算 ========== */
void compute(enum oper op) {
    DataType tmp;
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
        printf("%.2f\n", popNum());   // 保留两位小数
    else
        printf("Error in the expression!\n");

    return 0;
}