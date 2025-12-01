// main.cpp 是一个 C++ 源文件 (source file)，需要经过编译才能变成可执行文件

// 这是一个 C++ 头文件 header file
// 头文件是不会被编译的，只有源文件会被编译
// 当使用 include 包含头文件时，头文件的全部代码会被复制粘贴到 include 这一行
// 此时该头文件（中的代码）才会被编译
#include <iostream>
#include "Log.h"

// 为什么 Debug 模式下运行效率显著低于 Release 模式？
// - Debug 模式下默认不开启 Optimization 优化，而 Release 下会开启 Max Speed Optimization
// 预编译器 Preprocessor：什么情况下 header file 头文件才会被编译？
// - 当 header file 被 include 到需要编译的 .cpp 源文件中时

// C++ 编译： C++源文件 -> .obj中继文件 -> 多个.obj文件通过linker连接 -> 编译为.exe可执行文件
// 使用 Control + F7 编译源文件不会触发 link 步骤，只会编译当前源文件
// 只有使用 Build 构建整个项目时，linking 才会发生

// 编译错误代码 Error Code
// Compile 阶段发生的错误称为编译错误（通常为语法错误），错误代码由 C 开头
// Linking 阶段发生的错误称为链接错误，错误代码由 LNK 开头

// 所有 .exe 程序必须有一个入口点函数，通常为 main 函数，但不一定是 main 函数（可以修改）

void Log(const char* message);
void Log(int number);

int Multiply(int a, int b);

int main() {
    // 这句话其实是一个流式操作
    std::cout << "Hello, World!" << std::endl;
    // 它可以写成这样（当然这样并不合法）
    // CODE: std::cout.print("Hello, World!").print(std::endl);
    // 流插入运算符 << 实际上是一个重载的运算符函数，可以视作⬇
    // CODE: operator<<(operator<<(std::cout, "Hello, World!"), std::endl);

    // 对 std::cout 进行包装，可以创建出自己的 Log 函数
    Log("Log: Hello World");
    Log(Multiply(2, 3));

    MacroInlineLog("Inline: Hello world!");
    MacroStaticLog("Static: Hello world!");

    // 这一行有没有都无所谓
    // main 函数是特殊的 int 类型函数，无需返回值
    return 0;
}