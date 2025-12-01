#include <iostream>
#define LOG(x) std::cout << x << std::endl

class Default {
    // Default() {}   这个可以隐藏默认的构造函数（设为 private）
public:
    float X, Y;
    // Default() = delete;  这个可以删除默认的构造函数
    Default(): X(0.0f), Y(0.0f) { LOG("Create Default Class!"); }
    Default(const float x, const float y): X(x), Y(y) { LOG("Create Default Class!"); }
    ~Default() {
        LOG("Deconstructed Default Class!");
    }
    void Print() const {
        std::cout << X << "," << Y << std::endl;
    }
};

// 这个函数是 d 的一个完整生命周期
// 函数开始时 d 实例化完成，创建了一个 Default 实例
// 函数结束时 d 自动销毁，因为 d 的作用域仅有这个函数内部
void Lifespan() {
    Default d;
    d.Print();
}

int main() {
    Lifespan();

    Default d1(10.0f, 30.0f);
    d1.Print();
    d1.~Default();  // 析构函数可以手动调用，但不会释放任何资源，只是调用了该函数内的代码（不推荐手动调用）
    return 0;
}