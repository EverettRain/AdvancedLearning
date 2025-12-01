#include <iostream>
#define LOG(x) std::cout << x << std::endl

void ForEach(const std::vector<int>& values, void(*Func)(int)) {
    for (const int value : values) {
        Func(value);
    }
}

void ForEachWithFunction(const std::vector<int>& values, const std::function<void(int)>& Func) {
    for (const int value : values) {
        Func(value);
    }
}

void PrintValue(const int value) {
    LOG("[Normal] Value: " << value);
}

int main() {
    const std::vector<int> values = { 1, 2, 3, 4, 5 };
    auto lambda = [](const int value) { std::cout << "[Lambda] Value: " << value << std::endl; };
    // 这个地方进行了隐式转换：将非捕获的 Lambda 转换为函数指针，但有捕获的 Lambda 不可转换
    ForEach(values, lambda);

    int a = 5;
    // 这个 Lambda 通过引用捕获了外部变量 a 并尝试在函数内部输出，此处不可以使用上面的 ForEach 函数
    auto lambda2 = [&](const int value) { std::cout << "Captured Variable: " << a << std::endl; };
    // 所以使用 std::function 作为形参而不是传统 Lambda 作为形参的函数，可以进行有捕获 Lambda 的转换
    ForEachWithFunction(values, lambda2);

    const std::vector<int> array = { 1, 5, 4, 2, 3 };
    // 下面这一行使用 std::find_if 获取迭代器，并将迭代器内的值解引用并输出
    // 这里使用 Lambda 可以实现在 find_if 内部进行判断该值是否符合条件
    auto it = std::find_if(array.begin(), array.end(), [](const int value) { return value > 3; });
    LOG(*it);

    return 0;
}