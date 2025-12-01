#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 这是一个接口，但在 C++ 中不存在单独的 interface 关键词，接口是一个只实现纯虚方法的类
// 在 C++ 中，如果一个类继承自接口类，则其必须重写实现所有接口中的纯虚方法，否则无法实例化
class IGetClassName {
public:
    virtual std::string GetClassName() = 0;
    virtual ~IGetClassName() = default;
};

class Entity : public IGetClassName {
public:
    virtual std::string GetName() { return "Entity"; }
    std::string GetClassName() override { return "Entity"; }
};

class Player : public Entity {
    std::string m_Name{};
public:
    Player(const std::string& name): m_Name(name) {}
    std::string GetName() override { return m_Name; }
    std::string GetClassName() override { return "Player"; }
};

void PrintClassName(IGetClassName* obj) {
    LOG(obj->GetClassName());
}

// 这里使用了运算符 -> 而不是 . 来访问对象成员函数，是因为这里传入的对象实际上只是一个地址值
// 如果使用 . 来访问对象，会报错 entity 不是一个对象
// 所以必须使用 -> 来访问地址对应对象的成员函数，这一运算符实际等同于 CODE: (*entity).GetName()
// 即先对传入地址进行解引用获取对象，再使用 . 获取该对象的成员函数
void PrintName(Entity* entity) { LOG(entity->GetName()); }

int main() {
    Entity* e = new Entity();
    PrintClassName(e);

    Player* p = new Player("Cherno");
    PrintClassName(p);

    return 0;
}