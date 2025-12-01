#include <iostream>
#define LOG(x) std::cout << x << std::endl

using string = std::string;

class Entity {
    string m_Name;
public:
    Entity(): m_Name("Unknown") {}
    Entity(const string& name): m_Name(name) {}
    ~Entity() {
        LOG("Destruct Entity!");
    }
    const std::string& GetName() {
        return m_Name;
    }
};

// 实际开发中优先考虑栈分配
// 栈空间通常只有几 MB（1-8MB），而堆空间几乎无限制，在栈上存储内容超出栈空间时会发生栈溢出
// 对可能造成栈溢出的过大对象，使用堆分配进行存储
int main() {
    // 在栈上实例化对象
    // 在栈上实例化的对象会在作用域结束时自动被弹出销毁，无法在作用域外访问得到
    // 什么情况下在栈上实例化对象：
    // 当对象占用不大时，推荐在栈上实例化，因为在栈上实例化更加节省性能，更快更安全
    Entity entity;
    LOG(entity.GetName());

    Entity* e;
    // 花括号包围的代码块会被自动设为一个作用域
    {
        // 在堆上实例化对象
        // 在堆上实例化的对象不会以作用域作为生命周期，而是会从实例化起一直储存在堆中
        // 所以堆上的对象必须在使用完成后通过 delete 进行手动删除，否则会造成内存泄露
        // 什么情况下在堆上实例化对象：
        // 当对象占用过大、存储内容过多，以致不确定栈的空间是否足够存储此类对象时，使用堆来存储对象
        // 当对象需要全局访问，且不应该在作用域结束时被自动销毁时，使用堆存储对象
        Entity* entity1 = new Entity("Cherno");
        e = entity1;
        LOG(entity1->GetName());
    }
    delete e;

    // 当使用 new + 数据类型关键字时，实际会执行以下的步骤：
    // 1. 操作系统根据你写入的数据类型，以字节为单位确定堆上需要分配的内存空间，比如 new int 分配 4 字节空间
    // 2. 操作系统浏览其空闲内存列表，在其中找到一个包含该空间大小的连续内存块，在一行内存中找到此大小的连续空闲地址（该步骤较慢）
    // 3. 操作系统返回指向这个空闲地址的指针
    // 4. 在该空闲地址实例化一个该类的对象，并调用构造函数
    int* space = new int[50];                   // 这里在堆上分配 4 * 50 = 200 字节内存
    Entity* e0 = new Entity();                  // 这里分配 Entity 的内存，大小为 sizeof(Entity) 字节
    Entity* entities = new Entity[50];          // 这里分配 50 个 Entity 的内存，同时在堆的一行内实例化了 50 个 Entity 对象
    Entity* placedEntity = new(space) Entity(); // 这里在 space 分配的空间上实例化了一个 Entity 对象

    // new 关键字实际上功能类似调用下面这两行 C 风格代码
    Entity* ex = (Entity*)malloc(sizeof(Entity));
    new(ex) Entity();

    LOG(e0->GetName());
    LOG(entities->GetName());
    LOG(ex->GetName());
    LOG(placedEntity->GetName());

    delete e0;
    delete[] entities;
    delete[] space;

    // delete 关键字实际上功能类似于调用下面的代码
    ex->~Entity();
    free(ex);

    return 0;
}