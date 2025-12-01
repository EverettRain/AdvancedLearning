#include <iostream>

// 需要注意的是，断点、条件断点、记录断点作为调试工具，通常会显著降低程序运行速度
// 所以在程序的 release 版本中，需要检查并去除这些调试工具的代码部分，避免影响性能

void delay(int t) {
    while (t--) {
        for (int i = 0; i < 5000; i++) {
            for (int j = 0; j < 100; j++) {
            }
        }
    }
}

struct vec2 {
    double x, y;
    vec2(double xa, double ya) : x(xa), y(ya) {}
};

std::ostream& operator<<(std::ostream& stream, const vec2& vector) {
    stream << "(" << vector.x << ", " << vector.y << ")";
    return stream;
}

int main() {
    size_t x = 0, y = 0;
    while (1) {
        std::cout << "Please Enter X and Y: ";
        double x, y;
        std::cin >> x >> y;
        vec2 record(x, y);
        // 下面一行使用了记录断点，使用 (x, y): ({x}, {y}) 记录输入的 x 与 y 值
        // 新增的断点通常不会打断程序的执行（但需要更加健壮的 C++ 代码），允许运行中途直接调试
        // 这意味着开发者可以直接在运行期间遇到 bug 时实时添加断点而不影响程序运行
        std::cout << record << std::endl;
    }
}
