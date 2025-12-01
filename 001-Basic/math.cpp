// #define INTEGER int
//
// INTEGER Multiply(const int a, const int b)
// #include "Stupid-try/StartBrace.h"
//     const INTEGER result = a * b;
//     return result;
// #include "Stupid-try/EndBrace.h"
// 上面这个函数还真能编译
// 充分说明了 #include 复制粘贴的强大能力👍

// const char* Log(const char* message) {
//     return message;
// }

int Multiply() {
    // 如果开启了编译优化 Optimization，这里的 5*2 会被直接优化为 10
    // 这就是运行时常量的优化：constant folding 常量折叠
    // 在汇编代码中显示为：
    // CODE: mov w0, #10  ; 直接将10放入返回值寄存器
    // CODE: ret
    return 5 * 2;
}

int Multiply(const int a, const int b) {
    // 这里我没有使用该函数的返回值，即该函数没有起任何作用（无输入输出，无值交互）
    // 在该等级优化下，这个函数的调用被保留了
    // 但在更高等级的优化下，这个函数的调用很可能被完全删去
    // Log("Multiply");
    return a * b;
}