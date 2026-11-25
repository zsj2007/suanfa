1️⃣ Box.h — 头文件（设计图纸）
cpp

#ifndef BOX_H    // ← 防重复包含，意思是"如果没有定义过 BOX_H"
#define BOX_H    // ← 那就定义它，防止下面内容被重复导入

class Box       // ← 声明一个叫 Box 的类
{
public:
    double length;     // 长
    double breadth;    // 宽
    double height;     // 高
    Box(double l, double b, double h);  // ← 声明"有这个构造函数"
    double volume();                     // ← 声明"有计算体积的方法"
};

#endif             // ← 结束防重复包含

它在干什么？

    只写类的骨架（有什么变量、有什么函数）
    函数只写签名（名字、参数、返回值），不写具体怎么实现
    相当于给编译器一份"目录"，告诉它 Box 类有哪些东西可以用

    💡 #ifndef / #define / #endif 这组东西叫头文件卫士，防止同一个头文件被多次引用导致重复定义错误。你每次写头文件都按这个模板写就行。
Box.cpp — 实现文件（施工手册）
cpp

#include <iostream>    // 引入标准输入输出库
#include "Box.h"       // ← 引入自己写的头文件（必须！）
using namespace std;   // 使用标准命名空间

// 这里才真正写"构造函数怎么干活"
Box::Box(double l, double b, double h)
{
    length = l;      // 把传入参数 l 赋给成员变量 length
    breadth = b;     // 把传入参数 b 赋给成员变量 breadth
    height = h;      // 把传入参数 h 赋给成员变量 height
}

// 这里才真正写"volume 函数怎么算体积"
double Box::volume()
{
    return length * breadth * height;  // 长 × 宽 × 高
}
关键语法 Box:: 是什么意思？

    :: 叫作用域解析运算符（scope resolution operator）
    Box::Box(...) 意思是："Box 类里面的那个构造函数"
    Box::volume() 意思是："Box 类里面的那个 volume 方法"
    如果不加 Box::，编译器就不知道这个函数属于哪个类

它在干什么？

    把头文件里声明的每个函数，在这里写出具体代码
    这里是真正写逻辑的地方

3️⃣ main.cpp — 主程序文件（使用入口）
cpp

#include <iostream>    // 引入标准输入输出库
#include "Box.h"       // ← 引入 Box 类的头文件，这样才能用 Box

using namespace std;

int main()             // ← 程序从这里开始执行
{
    // 创建一个 Box 对象，传入长宽高
    Box b(80.0, 50.0, 40.0);
    
    // 调用 b 的 volume() 方法，计算体积并输出
    cout << "Volume of box: " << b.volume() << endl;
    
    return 0;          // 程序正常结束
}

它在干什么？

    程序启动的入口（所有 C++ 程序的 main 函数从这里开始跑）
    包含头文件后，就可以直接使用 Box 类了
    你只需要关心"怎么用 Box"，不需要关心 Box 内部怎么实现的
