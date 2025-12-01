#pragma once

#include <iostream>

// 这里使用 static 表示该函数只对使用 #include 引入的文件的内部有效
// 即只会被引入脚本内联，Linker 将不会处理这个函数，使其对其他 .obj 文件都不可见
static void MacroStaticLog(const char* message) {
    std::cout << message << "\n";
}

// 这里使用 inline 表示内联函数，即函数体会在调用处展开
// 此时不会将变量传入该函数进行处理，而是直接在调用处处理
inline void MacroInlineLog(const char* message) {
    std::cout << message << "\n";
}

// 这个函数犯了一个非常经典的 C++ 错误
// 实际上这个函数不会输出完整的 message 字符串内容，而是输出 message 第 10 个字符开始后面的内容
// 因为 '\n' 的 ASCII 码为 10，所以 message + '\n' 等同于 message + 10
// 即实际上是先将指针后移 10 位，再按指针自增顺序输出后面的内容
inline void PointerLog(const char* message) {
    std::cout << message + '\n'; // std::cout << message + 10
}