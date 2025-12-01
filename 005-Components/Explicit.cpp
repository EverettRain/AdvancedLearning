#include <iostream>
#define LOG(x) std::cout << x << std::endl

using string = std::string;

// explicit 关键字的唯一功能：强制只允许使用显式构造函数
class Entity {
    string m_Name;
    int m_Age;
    char m_Level;
public:
    Entity(int age): m_Name("Unknown"), m_Age(age), m_Level('D') {}
    Entity(const char level): m_Name("Unknown"), m_Age(-1), m_Level(level) {}
    // 如果在构造函数前使用 explicit 关键字，则禁止其通过隐式构造函数调用，只能显式调用
    explicit Entity(const string& name): m_Name(name), m_Age(-1), m_Level('D') {}

    const string& GetName() const {
        return m_Name;
    }
};

void PrintEntity(const Entity& entity) {
    // Operation ...
    LOG(entity.GetName());
}

int main() {
    // 通过类的构造函数进行自动的隐式转换，即隐式构造函数
    // 但由于其中一个构造函数需要传入 string 类型，而 "Cherno" 字符串为 const char[7]，需要再手动转换一次
    // 即通过自带的 const char* -> std::string 方法转换一次，再隐式转换为 Entity 类
    // 使用隐式转换可以简化代码，但考虑可读性通常不使用
    Entity a = 22;
    // Entity b = string("Cherno");    使用 explicit 后不再允许隐式构造
    Entity b("Cherno");        // 但可以显式构造
    Entity c = 'E';
    // 下面的代码为传统的构造函数（显式构造函数）
    Entity d(27);
    Entity e("Hyper");

    PrintEntity(25);
    // PrintEntity(string("Cherno"));        使用 explicit 后不再允许隐式构造
    PrintEntity(Entity("Cherno"));   // 但可以显式构造
    return 0;
}