#include <iostream>
#define LOG(x) std::cout << x << std::endl

void HelloWorld() {
    LOG("Hello World!");
}

int HelloWorldValue(const int value) {
    LOG("Hello World! Value is " << value);
    return value;
}

void NormalUsage() {
    // 使用无返回值、无形参的函数指针指向 HelloWorld 函数
    // 且将该函数指针命名为 HelloWorldFunc
    void(*HelloWorldFunc)() = HelloWorld;
    // 上面的声明是传统 C 风格，现代 C++ 也可以直接使用 auto 关键字替代函数指针的声明
    const auto Hello = HelloWorld;
    // 或者使用 typedef 给函数指针设定名称为 Cherno
    typedef void(*Cherno)();
    const Cherno Ciallo = Hello;

    Hello();
    HelloWorldFunc();
    Ciallo();

    // 如果需要设定函数指针的返回值和形参，则需要修改定义
    int(*ValueHello)(int) = HelloWorldValue;

    ValueHello(8);
    ValueHello(5);
    ValueHello(0);
}

// 函数指针的应用：回调函数在 C++ 中的实现
void ForEach(const std::vector<int>& values, void(*Func)(int)) {
    for (const int value : values) {
        Func(value);
    }
}

void PrintValue(const int value) {
    LOG("[Normal] Value: " << value);
}

void AdvancedUsage() {
    const std::vector<int> values = { 1, 2, 3, 4, 5 };
    ForEach(values, PrintValue);
    std::cout << std::endl;
    // 这里使用了 Lambda 匿名函数简化原本的 PrintValue 函数
    ForEach(values, [](const int value) { std::cout << "[Lambda] Value: " << value << std::endl; });
}

int main() {
    // NormalUsage();
    AdvancedUsage();

    return 0;
}