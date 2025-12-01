#include <iostream>
#define LOG(x) std::cout << x << std::endl

class Entity {
    int x, y;
public:
    Entity(): x(0), y(0) {}
    Entity(const int x, const int y): x(x), y(y) {}
    void Print() const {
        LOG("(" << x << "," << y << ")");
    }
};

// 这是一个自实现的智能指针，如果需要调用其中存储指针内的对象方法，传统需要使用 GetPtr() 函数
// 但这里通过重载运算符来实现，即可以像直接操控指针对象一样，通过 -> 箭头操作符调用其内部方法
class ScopedPtr {
    Entity* m_Ptr;
public:
    ScopedPtr(Entity* ptr): m_Ptr(ptr) {}
    ~ScopedPtr() { delete m_Ptr; }
    Entity* GetPtr() {
        return m_Ptr;
    }
    Entity* operator->() {
        return m_Ptr;
    }
    // 同时提供 const 版本的运算符重载
    const Entity* operator->() const {
        return m_Ptr;
    }
};

struct Vector3 {
    float x, y, z;
};

int main() {
    ScopedPtr ptr = new Entity(1, 5);
    // 使用传统返回指针方法获取实际的对象指针并执行对象内的方法
    ptr.GetPtr()->Print();
    // 使用重载的运算符、像直接调用指针一样获取指针并执行其方法
    ptr->Print();
    const ScopedPtr constptr = new Entity(2, 2);
    constptr->Print();

    // 这里通过几个步骤获取到 Vector3 中三个 float 变量各自的偏移量
    // 得到 x 偏移量为 0，y 为 4，z 为 8
    // 首先将空指针（地址为 0）转化为 Vector3 类型指针，然后获取到指针内的 z 变量
    // 然后对获取到的 y 变量通过取地址符 & 得到其内存地址
    // 由于基地址是0 / nullptr，所以 &((Vector3*)0)->z 得到的地址值就是 z 成员相对于结构体开始位置的偏移量
    // 再将这个地址转换为 long long 类型并打印出来
    // 注意：这里是 64 位 ARM 系统，指针长度为 8 个字节，所以需要使用 long long，如果是 32 位，则指针为 4 字节长，使用 int 即可
    const long long offset = (long long)&((Vector3*)nullptr)->z;
    LOG(offset);

    return 0;
}