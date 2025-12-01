#include <iostream>

// C++ 风格的类型转换只有下面四类：static_cast, dynamic_cast, reinterpret_cast, const_cast
// 其中 reinterpret_cast 的作用为强制类型转换（直接转译），可以实现的功能与类型双关 TypePunning 类似
// 需要注意的是，C++ 风格转换不做任何 C 风格转换无法做到的事情，只是引入更多检查机制，可能拖慢代码（基本忽略不计）
// C++ 风格转换最重要的作用是便于检查，由于 C 风格转换没有使用任何关键字，所以很难搜寻并排查问题，而前者可以搜索 cast

class Base {
public:
    Base() { std::cout << "Base Constructor\n"; }
    virtual ~Base() { std::cout << "Base Destructor\n"; }
};

class Derived : public Base {
public:
    Derived() { std::cout << "Derived Constructor\n"; }
    ~Derived() override { std::cout << "Derived Destructor\n"; }
};

class AnotherClass : public Base {
public:
    AnotherClass() { std::cout << "AnotherClass Constructor\n"; }
    ~AnotherClass() override { std::cout << "AnotherClass Destructor\n"; }
};

int main() {
    // C-style Type Conversion
    double a = 5;
    double value = (int)a + 5.35;
    std::cout << value << std::endl;

    // C++ Style Type Conversion
    double b = 5;
    double cppvalue = static_cast<int>(b) + 8.35;
    std::cout << cppvalue << std::endl;

    Derived* derived = new Derived();
    Base* base = derived;

    // 使用 dynamic_cast 检验 base 类型是否为 AnotherClass
    // 因为 dynamic_cast 在执行转换时会自动检查转换条件，不符合条件的状况输出为 null
    // 在这个情况下，base 值为 Derived 类，所以 ac 得到的值实际为 null，只需检查该值是否为 null 即可
    AnotherClass* ac = dynamic_cast<AnotherClass*>(base);
    if (ac) std::cout << "ac is an AnotherClass Type" << std::endl;
    else std::cout << "ac is not an AnotherClass Type" << std::endl;

    return 0;
}
