// C++ 是一门非常强大的语言，所以 C++ 的变量不只有其类型提供的功能
// C++ 的变量不受类型限制，所有变量之间只有大小的区别
#include <iostream>
#include "Log.h"

// 函数通常不包含在任何类中，类中的函数称作方法
int Multiply(const int a, const int b) {
    return a * b;
}

// 事实上，使用函数比直接内联代码在性能上要慢得多，所以不要过度包装代码
// 确保只有重复的代码块使用函数包装，或者使用 inline 内联函数减少性能开销
void MultiplyAndLog(const int a, const int b) {
    std::cout << a * b << std::endl;
}

// 这个函数中发生一个经典的常量折叠，即编译器已经明确知道 comparisonResult 永远为 false
// 因为 x 恒为 5 而 comparisonResult 需要 x 为 6，所以整个函数只有最后一行代码会执行
// 所以编译时，从 x 赋值到 if 语句的全部内容都会被删除，整个 ConstantFolding 只会剩下最后一行代码
// 这个操作在 Debug 下不会发生，需要更高等级的 Optimization 优化（比如 Release 模式）
void ConstantFolding() {
    int x = 5;
    bool comparisonResult = x == 6;
    if (comparisonResult) {
        Log("Constant Folding Log here");
    }
    Log("Finally Log here");
}

// if 语句实际只是检测一个 bool 类型的值是否为 false，如果不为 false 则跳入 if 程序块执行，否则跳过 if 程序块
// 如果传入 if 语句的不为 bool 类型变量，则 if 会检测该变量是否为 0 或 null/nullptr，如果是则执行 false 逻辑
// 需要注意：C++ 并不包含名为 else if 的关键字，else if 实际上就是一个 else 关键字套在 if 关键字外
// 且下面的函数实际上只会执行第一个 if，后面的代码全部不会执行，即使 ptr 变量可以改变，else if 部分依旧不会执行
void ElseIf() {
    const char* ptr = "Hello";
    if (ptr) {
        Log(ptr);
    } else if (ptr == "Hello") {
        Log("Ptr is Hello");
    } else {
        Log("Ptr is Null");
    }

    // 下面是一个 else if 语句的展开示例

    const int i1 = std::cin.get();
    const int i2 = std::cin.get();
    const int i3 = std::cin.get();

    if (i1) { Log("i1 if statement part"); }
    else if (i2) { Log("i2 else if statement part"); }
    else if (i3) { Log("i3 else if statement part"); }
    else { Log("else statement part"); }

    // 上面这个 else if 语句展开后就是下面的样子

    if (i1) { Log("i1 if statement part"); }
    else {
        if (i2) { Log("i2 else if statement part"); }
        else {
            if (i3) { Log("i3 else if statement part"); }
            else {
                Log("else statement part");
            }
        }
    }
}

// main 函数是个特殊的函数，在 Debug 模式下也不需要给定返回值
// 其他函数在 Debug 模式下一定需要返回与给定值类型一致的值，否则会编译错误
// 但其他函数在 Release 模式下编译会忽略这个问题，不会报错需要返回值
int main() {
    // 如果 float 类型后不跟 'f' 则该变量为 float
    float value1 = 1.3f;
    double value2 = 2.2;
    // 无论 a 的值为多少，bool 类型只会判断其是否为 0
    // bool 值为 0 则是 false，其余值全为 true，无论正负
    // bool a = -100;  => true
    // std::cout << a << std::endl;
    // MultiplyAndLog(3, 8);
    // MultiplyAndLog(12, 20);
    // MultiplyAndLog(90, 45);
    InitLog();
    Log("Try to use the Log Function here.");

    int a = 8;
    const char* string = "Hello";

    for (int i = 0; i < 5; i++) {
        const char c = string[i];
        std::cout << c << std::endl;
    }

    return 0;
}