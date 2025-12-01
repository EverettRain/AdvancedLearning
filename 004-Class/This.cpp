#include <iostream>
#define LOG(x) std::cout << x <<std::endl

class Entity {
    int x, y;
public:
    // 使用成员初始化列表可以直接用与成员名称相同的形参进行初始化
    // Entity(const int x, const int y): x(x), y(y) {}

    // 但如果不使用成员初始化列表，则必须用到 this 指针，或将形参与成员名称区别
    Entity(const int x, const int y) {
        Entity* e = this;
        e->x = x;       // 你可以先将 this 赋值给 e 再操作
        this->y = y;    // 当然也可以直接使用 this 操作
    }
};

int main() {
    Entity e(0, 0);
    return 0;
}