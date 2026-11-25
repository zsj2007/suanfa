#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXSIZE 100



// ��������
enum symbol { NUM, OP, EQ, OTHER };

// ���������
enum oper { EPT, ADD, MIN, MUL, DIV, LEFT, RIGHT };

// ��������ȼ�
int Pri[] = {-1, 0, 0, 1, 1, 2, 2};
union sym {
    int num;
    enum oper op;
};
// ����ջ
int Num_stack[MAXSIZE];   // ����ջ
enum oper  Op_stack[MAXSIZE];    // �����ջ
int Ntop = -1;            // ����ջ��
int Otop = -1;            // �����ջ��

// ջ��������
void pushNum(int num) {
    Num_stack[++Ntop] = num;
}

int popNum() {
    return Num_stack[Ntop--];
}

void pushOp(enum oper op) {
    Op_stack[++Otop] = op;
}

enum oper popOp() {
    return Op_stack[Otop--];
}

enum oper topOp() {
    return Op_stack[Otop];
}

// ���㺯��
void compute(enum oper op) {
    int a, b;
    switch(op) {
        case ADD:
            pushNum(popNum() + popNum());
            break;
        case MIN:
            a = popNum();
            b = popNum();
            pushNum(b - a);  // ע��˳��
            break;
        case MUL:
            pushNum(popNum() * popNum());
            break;
        case DIV:
            a = popNum();
            b = popNum();
            pushNum(b / a);  //
            break;
    }
}

// ��ȡ��һ������
enum symbol getSym(union sym* item) {
    int c;
    while ((c = getchar()) != '=') {
        if (c >= '0' && c <= '9') {
            int n = 0;
            while (c >= '0' && c <= '9') {
                n = n * 10 + c - '0';
                c = getchar();
            }
            ungetc(c, stdin);  // �ѷ������ַ��ƻ�ȥ
            item->num = n;
            return NUM;
        }
        switch(c) {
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
    return EQ;
}

// �������߼�
void operate(enum oper op) {
    if (op != RIGHT) {
        // ��ǰ��������ȼ� <= ջ�����ȼ����ȼ���ջ��
        while (Pri[op] <= Pri[topOp()] && topOp() != LEFT) {
            compute(popOp());
        }
        pushOp(op);
    } else {
        // ���������ţ����㵽������
        enum oper t;
        while ((t = popOp()) != LEFT) {
            compute(t);
        }
    }
}

int main() {
    union sym item;
    enum symbol s;
    
    while ((s = getSym(&item)) != EQ) {
        if (s == NUM)
            pushNum(item.num);
        else if (s == OP)
            operate(item.op);
        else {
            printf("Error in the expression!\n");
            return 1;
        }
    }
    
    // ����ʣ�������
    while (Otop >= 0) {
        compute(popOp());
    }
    
    if (Ntop == 0)
        printf("%d\n", popNum());
    else
        printf("Error in the expression!\n");
    
    return 0;
}

