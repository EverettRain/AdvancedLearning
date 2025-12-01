#include <iostream>

// 本课的唯一重点：如果一个类允许有子类派生，则必须将析构函数声明为 virtual 允许重载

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

// 如果在生成该子类时使用多态，则一定会造成内存泄露，大小为 20 字节 / 对象
// 该子类中存在一个指针变量，且调用构造函数时会自动在堆上分配 20 字节空间
// 这部分空间理论上会在析构函数中回收，但由于多态析构不调用子类析构函数，所以这部分空间会泄漏
class MayLeak : public Base {
    int* m_Array;
public:
    MayLeak() { m_Array = new int[5]; std::cout << "MayLeak Constructor\n"; }
    ~MayLeak() { delete m_Array; std::cout << "MayLeak Destructor\n"; }
};

int main() {
    Base* base = new Base();
    delete base;
    std::cout << "--------------------------------\n";
    // 这里实例化了一个派生自 Base 类的子类 Derived
    // 子类的生命周期会依次执行：父类构造 -> 子类构造 -> 子类析构 -> 父类析构
    // 由于这里没有涉及多态，指针类型与创建的对象实例类型匹配，所以不使用虚析构函数不会造成问题
    Derived* derived = new Derived();
    delete derived;
    std::cout << "--------------------------------\n";
    // 这里通过多态实例化了一个派生自 Base 类的子类 Derived
    // 由于将 Derived 类实例化到 Base 指针中，所以不会调用子类的析构函数
    // 即子类的生命周期会依次执行：父类构造 -> 子类构造 -> 父类析构
    // 这是非常危险的，容易造成子类的内存泄露，以及其他可能的未定义行为
    Base* poly = new Derived();
    delete poly;
    return 0;
}