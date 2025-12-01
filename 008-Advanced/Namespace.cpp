#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 命名空间的主要作用就是避免名称冲突
// 在没有命名空间的情况下（比如 C 语言）就只能通过特定函数名来避免名称冲突
// 比如 C 语言库 GLFW 会在所有函数前加上 glfw 来避免重名（glfwInit）

// C++ 中的类本身就是一个命名空间
// 尽可能不要使用 using namespace 语句，或者严格限制在某一作用域内使用
// 永远不要在头文件内使用 using namespace 语句，这与命名空间避免名称冲突的功能背道而驰

namespace apple {
    void print(const std::string& text) {
        LOG(text);
    }
    void print_again() {}
}

namespace orange::function {
    void print(const char* text) {
        std::string temp = text;
        std::reverse(temp.begin(), temp.end());
        LOG(temp);
    }
}

int main() {
    apple::print("Hello World");
    orange::function::print("Hello World");

    using apple::print;
    print("Apple Print");
    apple::print_again();

    namespace org = orange::function;
    org::print("!OLLEH :EGNARO");

    return 0;
}