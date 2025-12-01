#include <iostream>

#define LOG(x) std::cout << x << std::endl;

void Pointer() {
    int var = 8;
    int* intptr = &var;
    *intptr = 10;

    char* buffer = new char[8];
    memset(buffer, 0, 8);
    LOG(buffer);
    char** ptr = &buffer;
    LOG(ptr);
    delete[] buffer;
}

// 这是指针版本的自增函数，为了能改变外部传入参数的值，需要获取外部参数的地址
// 再通过解引用该地址获取值，并直接对该地址的值进行操作，从而改变外部参数值
void IncrementPtr(int* value) {
    (*value)++;
}

// 引用只是指针的一种语法糖，旨在使内存操作的代码更整洁简短
// 没有任何操作是只有引用能做但指针不能做的
// 且引用的本质是一个常量指针，初次赋值后不能修改引用对象
// 声明一个引用时，必须立即给该引用赋值，因为它必须是某个值的引用，不能为空
// 这个函数是对上面 IncrementPtr 的改进，可以直接传入引用避免对指针的解引用
void IncrementRef(int& value) {
    value++;
}

void Reference() {
    int var = 8;
    int& ref = var;   // ref 是变量 var 的引用或别名
    ref++;
    LOG(var);
    IncrementPtr(&var);
    LOG(var);
    IncrementRef(ref);
    LOG(var);
}

int main() {
    Reference();
    return 0;
}