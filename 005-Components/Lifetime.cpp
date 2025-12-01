#include <iostream>
#define LOG(x) std::cout << x << std::endl

class Entity {
public:
    Entity() {
        LOG("Entity Created!");
    }
    ~Entity() {
        LOG("Entity Destroyed!");
    }
};

// 这是一个典型的 C++ 错误：在局部作用域内新建外部作用变量
// 这个函数内创建的所有变量，其作用域只有这个函数体（花括号括起来的部分），跳出作用域后所有变量都会被销毁
// 但这里在局部作用域内创建了一个数组，然后返回这个数组的指针（即内存地址）
// 但外部调用完这个函数后，函数结束时会回收这个地址的变量，此时返回的指针变为野指针，无法确定其指向的内存储存着什么变量
int* CreateArray() {
    int array[50];
    return array;
}

// 这个类可以存储一个 Entity 指针，并在类销毁的同时销毁这个 Entity 对象
// 即可以存储一个创建在堆上的 Entity 对象，将这个对象的生命周期修改为此类创建的当前作用域（前提是此类创建在栈上）
class ScopedPtr {
    Entity* m_Ptr;
public:
    explicit ScopedPtr(Entity* ptr): m_Ptr(ptr) {}
    ~ScopedPtr() { delete m_Ptr; }
};

int main() {
    // 下面的花括号包围着的就是一个空作用域，其中声明的 Entity 类会创建在栈上
    // 跳出作用域时，实例化的 Entity 类对象 e 也会被销毁
    // 但作用域外有一个创建在堆上的对象，这个对象不会随着作用域结束而销毁，必须手动 delete 或睡程序结束自动销毁
    // 可以通过 ScopedPtr 来将这个指针存储（注意是存储不是创建）在栈上，并随着 ScopedPtr 析构而销毁
    Entity* e0;
    {
        Entity e;
        e0 = new Entity;
        ScopedPtr e1(new Entity());
    }
    delete e0;
    return 0;
}