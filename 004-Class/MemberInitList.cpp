#include <iostream>
#define LOG(x) std::cout << x << std::endl

class Example {
public:
    Example() {
        LOG("Create Entity!");
    }
    Example(const int param) {
        LOG("Create Entity with " << param << "!");
    }
};

class Entity {
    int m_Score;
    std::string m_Name;
    Example m_Example;
public:
    // Entity() {
    //     m_Score = 0;
    //     m_Name = "Unknown";
    // }
    // Entity(const int score, const std::string& name) {
    //     m_Score = score;
    //     m_Name = name;
    // }

    // 在构造函数中使用成员初始化列表来初始化类内成员如下，而不是使用上面的传统方式初始化成员
    // 相比起传统构造函数内的初始化方式，成员初始化列表代码更加简洁美观，易于管理
    // 更加重要的是，在传统的构造函数体中，所有变量都会先被赋予空值，然后才会按照函数体中的代码进行初始化
    // 比如 std::string 类的 m_Score 使用传统初始化时，系统会先自动创建一个字符串，但不存储任何内容
    // 然后根据函数体内的赋值语句，新建一个指定值的字符串，即使用 std::string("Unknown") 创建新字符串后，将新字符串赋值给 m_Score
    // 此时原先创建的空字符串会被舍弃，即传统方式会创建两个字符串并舍弃一个，造成性能损耗
    // 同样的，如果类内成员包含其他类，也会先创建一个默认类，再根据函数体内语句创建一个带参数的新类并赋值给成员，舍弃掉原本的类
    // 即传统的构造函数类似下面的语句
    // Entity(const int score, const std::string& name) {
    //     # 系统自动操作 m_Score;   未进行赋值，值不确定
    //     # 系统自动操作 m_Name();  未进行赋值，值不确定
    //     m_Score = score;
    //     m_Name = name;
    // }

    // 但如果使用成员初始化列表，则不会发生性能浪费：
    // 成员在初始化列表内已经初始化完毕，此时构造函数还没有进入函数体，所以不会经过系统自动生成变量的步骤
    // 但需要注意的是，成员初始化列表的初始化顺序需要和成员定义的顺序一致，否则部分 IDE 可能告警
    // 比如下面的两个构造函数，分别使用传统方式和成员初始化列表初始化 Example 类型的成员变量 m_Example
    // 此时，第一个函数会先调用无参构造函数，实例化一个没有参数的 Example 对象，再调用有参构造函数，赋值给成员变量
    // 第二个构造函数则不会先执行 Example 的无参实例化，且可以将 Example(8) 直接写为传递参数 8 进入

    Entity(): m_Score(0), m_Name("Unknown") { m_Example = Example(8); }
    Entity(const int score, const std::string& name): m_Score(score), m_Name(name), m_Example(8) {}
    const std::string& GetName() {
        return m_Name;
    }
};

int main() {
    LOG("========== Entity 1 ==========");
    Entity e0;
    LOG("Name: " << e0.GetName());

    LOG("========== Entity 2 ==========");
    Entity e1(10, "Paradox");
    LOG("Name: " << e1.GetName());
    return 0;
}