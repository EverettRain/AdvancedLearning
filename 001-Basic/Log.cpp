// Log 函数实际在这个文件里，其可以单独编译，不会报错，但也没有任何效果
#include <iostream>

void Log(const char* message) {
    std::cout << message << std::endl;
}

void Log(const int integer) {
    Log(std::to_string(integer).c_str());
}

