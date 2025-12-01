#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 通过标记 virtual，实际是表示该函数可被子类重写
// 此时程序会自动在内存中维护一个虚表（VTable）用来存储虚函数信息和指针对应，具有一定内存占用开销
// 同时每次执行虚方法时，程序都需要遍历虚表来找到对应的函数，这是一个很小的性能开销
// 在现代的桌面系统中，虚方法带来的性能开销可以忽略不计，但如果是单片机开发，则需要根据 CPU 性能判断
class Entity {
public:
    virtual std::string GetName() { return "Entity"; }
};

// 这个类中的 GetName() 函数后跟的 override 关键字是可以不写的
// 但推荐始终为重写的虚方法加上 override 关键字增加代码可读性，方便后续维护
class Player : public Entity {
private:
    std::string m_Name{};
public:
    Player(const std::string& name): m_Name(name) {}
    std::string GetName() override { return m_Name; }
};

// 如果 GetName 不是虚方法，则这里只会通过传入参数的类型判断使用哪一个 GetName()
// 这里传入的是 Entity 类型，所以只会使用 Entity::GetName()，即使传入的实际是 Player
void PrintName(Entity* entity) { LOG(entity->GetName()); }

// TIP：为什么这里需要使用指针而不是直接使用对象作为变量类型？
// KEY：最根本的原因是：C++ 不会为父类与子类的区别而自动分配内存！！
// 因为子类继承自父类，且实现了子类自己的内容，所以子类的内存占用一定大于父类
// 在其他面向对象语言中（如 C#），所有的对象操作都在堆上进行，变量中只存储堆上对象的引用
// 当将子类直接赋给父类变量时，只是在赋值堆上对象的引用，实际是自动使用了指针操作
// KEY：但在 C++ 中没有这个功能！子类赋给父类变量时，多出的 8 字节内存会被截断，发生对象切片问题，此时子类只剩下父类功能！
// 但如果使用指针，由于指针始终存储 16 进制内存地址，所以指针的内存占用永远相同
// 将子类对象赋给父类指针变量时，只是将子类的地址赋给了父类指针，使得父类变量从指向父类变成了指向子类，实现了完整的功能切换
int main() {
    Entity* e = new Entity();
    PrintName(e);

    Player* p = new Player("Cherno");
    PrintName(p);

    return 0;
}