#include <iostream>
#define LOG(x) std::cout << x << std::endl

struct Vector3 {
    float x, y, z;
    Vector3(): x(10.0f), y(20.0f), z(30.0f) {}
};

// 堆分配和栈分配的性能差距来自分配方式的不同
// 栈分配只需要一行 CPU 指令，所以性能开销很小
// 堆分配需要调用 malloc 等分配内存、指定变量、最终 delete 变量，分配内存操作复杂，性能开销大
// 因为堆分配的开销集中在分配内存，所以如果预先在堆上分配内存块，再从预先分配的内存块中进行堆分配
// 此时堆分配性能与栈分配差别很小（几乎相同），但要处理 CPU Cache Miss 问题
int main() {
    // 栈分配，可以使用括号指定作用域
    {
        int value = 5;
    }
    int array[5];
    array[0] = 1;
    array[1] = 2;
    array[2] = 3;
    array[3] = 4;
    array[4] = 5;
    Vector3 vector;

    // 堆分配
    int* hvalue = new int;
    *hvalue = 5;

    int* harray = new int[5];
    harray[0] = 1;
    harray[1] = 2;
    harray[2] = 3;
    harray[3] = 4;
    harray[4] = 5;
    Vector3* hvector = new Vector3();

    delete hvalue;
    delete[] harray;
    delete hvector;

    return 0;
}