#include <iostream>

#define LOG(x) std::cout << x << std::endl

struct Entity {
    static int x, y;
    static void Print() {
        LOG(x << "," << y);
    }
};

class Singleton {
    int value = 42;
public:
    static Singleton& Get() {
        static Singleton instance;
        return instance;
    }
    void PrintValue() const { LOG("Value is: " << value); }
};

// 类内的静态变量必须用全局变量的声明方式进行声明
int Entity::x;
int Entity::y;

int main() {
    // Entity e;
    // e.x = e.y = 5;
    // e.Print();
    //
    // Entity e1;
    // e1.x = e1.y = 8;
    // e.Print();
    // e1.Print();
    // 上面的方法都不再起作用，因为无论你通过哪个实例调用 x、y、Print()，实际上都是在调用同一个静态实例
    // 所以可以直接像下面这样使用，直接调用全局的 static 变量
    Entity::x = Entity::y = 10;
    Entity::Print();

    Singleton::Get().PrintValue();

    return 0;
}