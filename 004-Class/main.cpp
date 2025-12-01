#include <iostream>

#define LOG(x) std::cout << x << std::endl

// 以下是关于全局变量的一些知识
// 如果你在任何函数和类之外定义变量，则该变量为全局变量
// 比如下面的 variable 就是全局变量，你可以在 Log.cpp 中通过 extern 访问到这个变量
// 但如果你给变量前加上 static 关键字，则该变量将对外部编译单元 .obj 隐藏，外部无法通过 extern 访问
int variable = 10;
static int privateVar = 10;

class Player {
public:
    int x;
    int y;
    int speed;
    void Move(const int xa, const int ya) {
        x += xa * speed;
        y += ya * speed;
    }
    void PrintPos() {
        LOG("Position is (" << x << "," << y << ")");
    }
};

// struct 与 class 只有一个区别：
// 即 class 默认成员为 private，而 struct 为 public
// 除此之外没有任何区别
// C++ 含有 struct 语法只是为了确保与 C 的兼容性
// C++ 中通常只在操作 Plain Old Data (POD) 时使用 struct，即旧式数据结构
// 比如 Vector3、Vector2 一类的向量结构
// 这类结构只需要存储几个数据（比如 x 与 y），而不需要存储操作（比如 Move 方法）
// 虽然不推荐在 struct 中存储大量方法，但 struct 依旧可以存储方法
// struct 通常不处理继承，但在 C++ 中 struct 可以继承自 class（有警告但不会报错）
struct Vector3 {
    float x, y, z;

    void Add(const Vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

int main() {
    Player player{};
    player.speed = 10;
    player.x = player.y = 0;
    player.PrintPos();
    player.Move(1, 1);
    player.PrintPos();
    return 0;
}