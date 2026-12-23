#include <iostream>
#include <cctype>
#include <stack>

// 符号类型
enum class Symbol { NUM, OP, EQ, OTHER };

// 运算符类型
enum class Oper { EPT = 0, ADD, MIN, MUL, DIV, LEFT, RIGHT };

// 运算符优先级（与 enum Oper 顺序对应）
const int priority[] = {-1, 0, 0, 1, 1, 2, 2};

// STL 栈
std::stack<int> numStack;
std::stack<Oper> opStack;

// 执行一次运算
void compute(Oper op) {
    int a, b;
    switch (op) {
        case Oper::ADD:
            a = numStack.top(); numStack.pop();
            b = numStack.top(); numStack.pop();
            numStack.push(a + b);
            break;
        case Oper::MIN:
            a = numStack.top(); numStack.pop();
            b = numStack.top(); numStack.pop();
            numStack.push(b - a);   // 注意减法和除法顺序
            break;
        case Oper::MUL:
            a = numStack.top(); numStack.pop();
            b = numStack.top(); numStack.pop();
            numStack.push(a * b);
            break;
        case Oper::DIV:
            a = numStack.top(); numStack.pop();
            b = numStack.top(); numStack.pop();
            numStack.push(b / a);
            break;
        default:
            break;
    }
}

// 读取下一个符号
Symbol getSym(Oper &op, int &num) {
    int c;
    while ((c = std::cin.get()) != '=') {
        if (std::isdigit(c)) {
            int n = 0;
            while (std::isdigit(c)) {
                n = n * 10 + c - '0';
                c = std::cin.get();
            }
            std::cin.putback(c);    // 退回多读的字符
            num = n;
            return Symbol::NUM;
        }
        switch (c) {
            case '+': op = Oper::ADD;   return Symbol::OP;
            case '-': op = Oper::MIN;   return Symbol::OP;
            case '*': op = Oper::MUL;   return Symbol::OP;
            case '/': op = Oper::DIV;   return Symbol::OP;
            case '(': op = Oper::LEFT;  return Symbol::OP;
            case ')': op = Oper::RIGHT; return Symbol::OP;
            case ' ': case '\t': case '\n': break;  // 跳过空白
            default: return Symbol::OTHER;
        }
    }
    return Symbol::EQ;
}

// 处理运算符
void operate(Oper op) {
    if (op != Oper::RIGHT) {
        // 当前运算符优先级 ≤ 栈顶优先级时，先计算栈顶
        while (!opStack.empty() &&
               opStack.top() != Oper::LEFT &&
               priority[static_cast<int>(op)] <= priority[static_cast<int>(opStack.top())]) {
            compute(opStack.top());
            opStack.pop();
        }
        opStack.push(op);
    } else {
        // 遇到右括号，一直计算到左括号
        while (!opStack.empty() && opStack.top() != Oper::LEFT) {
            compute(opStack.top());
            opStack.pop();
        }
        if (!opStack.empty()) {
            opStack.pop();  // 弹出左括号
        }
    }
}

int main() {
    Oper op;
    int num;
    Symbol s;

    while ((s = getSym(op, num)) != Symbol::EQ) {
        if (s == Symbol::NUM) {
            numStack.push(num);
        } else if (s == Symbol::OP) {
            operate(op);
        } else {
            std::cout << "Error in the expression!" << std::endl;
            return 1;
        }
    }

    // 计算剩余运算符
    while (!opStack.empty()) {
        compute(opStack.top());
        opStack.pop();
    }

    if (numStack.size() == 1) {
        std::cout << numStack.top() << std::endl;
    } else {
        std::cout << "Error in the expression!" << std::endl;
    }

    return 0;
}