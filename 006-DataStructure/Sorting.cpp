#include <iostream>
#include <vector>
#include <algorithm>
#define LOG(x) std::cout << x << std::endl

template<typename T>
void Print(const std::vector<T>& values) {
    for (T value : values) {
        std::cout << value << " ";
    }
}

int main() {
    std::vector<int> values = { 3, 5, 1, 4, 2 };

    // 不提供谓词，使用从小到大的默认排序
    std::sort(values.begin(), values.end());
    Print(values);

    std::cout << std::endl;

    // 提供 greate 谓词，变为从大到小的排序方式
    std::sort(values.begin(), values.end(), std::greater());
    Print(values);

    std::cout << std::endl;

    values = { 3, 5, 1, 4, 2 };

    // 提供自定义排序函数，该函数为一个 bool 返回值的匿名函数，传入两个变量
    // 如果返回值为 true，则第一个变量排在第二个变量之前
    // 如果返回值为 false，则第一个变量排在第二个变量之后
    // 自定义排序函数通常用于对自定义类列表的排序
    std::sort(values.begin(), values.end(), [](const int a, const int b) {
        // return a < b;  直接返回 a < b 则为从小到大的排序方式（因为 a < b 时返回 true，此时 a 会排在 b 前）
        // 下面的排序方式为从小到大排序，但会将 1 排到数组的末尾
        if (a == 1) return false;
        if (b == 1) return true;

        return a < b;
    });
    Print(values);

    return 0;
}