#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 模板代码实际上不存在于 C++ 源文件中，如果不调用模板函数或类，模板是不会被编译器编译的
// 在部分编译器中（比如 MSVC）如果模板未被调用，即使模板内存在语法错误，也不会报出编译问题
// 模板的实际工作方法是：当模板代码被调用且指定类型时，template 会自动根据指定的类型等模板值生成代码，粘贴到源文件内，再进行编译
// 即模板只在调用时动态生成调用对应类型的函数，比如下面的 Println 模板函数就会在编译时自动生成 3 种类型的 Println 重载代码
template<typename T>
void Println(T value) {
    LOG(value);
}

// 由于模板的代码是先自动生成并添加到源文件中，再进入编译环节的，所以模板参数（比如下面的 N）在进入编译时一定是常量
// 所以模板参数可以添加到必须使用编译时常量的位置（比如声明数组）
// 在 main() 函数的 Array<int, 2> array; 执行时，下面的模板会先将 T 和 N 用 int 和 2 代替，再将代替后的代码粘贴到源文件中
// 此时会得到一个完整的 Array 类，包含一个 int 类型、长度为 2 的数组，这也与 std::array 的实现原理非常类似
template<typename T, int N>
class Array {
    T m_Array[N];
public:
    int GetSize() const {
        return N;
    }
};

int main() {
    Println("Hello World!");
    Println<int>(100);
    Println(50.5f);
    Array<int, 2> array;
    LOG(array.GetSize());
    return 0;
}