#include <iostream>
#define WAIT std::cin.get()

// 还可以用 #ifdef PR_DEBUG，但 ifdef 语法通常不使用
#if PR_DEBUG == 1
#define LOG(x) std::cout << x << std::endl
#elif defined(PR_RELEASE)
#define LOG(x)
#endif

// 在行末使用反斜杠 \ 可以转义换行符，使得宏可以扩展到其他行
// 但反斜杠必须在行末而不是最后一个字符，即反斜杠后不允许有空格
#define HELLO                                                                                                          \
    void Hello() { std::cout << "Hello!" << std::endl; }

HELLO

int main() {
    // 虽然这里显示有问题，但其实代码没问题
    LOG("Hello World!");
    Hello();
    WAIT; // 不要在实际项目中写这样的宏！可读性很差！
    return 0;
}
