#include <iostream>
#define LOG(x) std::cout << x << std::endl

struct Vector2 {
    float x, y;
};

struct Vector4 {
    // 传统的使用类型双关的方法
    // float x, y, z, w;
    //
    // Vector2 &GetAPunning() {
    //     return *(Vector2 *) &x;
    // }

    // 使用联合体
    // 因为联合体中所有元素的占用内存都相同，所以下面的两个结构体也占用相同大小的内存
    // 所以下面的四个 float 类型变量可以用两个 Vector2 类型来读取
    // 因为四个 float 占用 4x4 = 16 个字节，两个 Vector2 占用 2x8 = 16 个字节
    // 此时 a 和 x, y 内存一致，b 和 z, w 内存一致
    union {
        struct {
            float x, y, z, w;
        };
        struct {
            Vector2 a, b;
        };
    };
};

void PrintVector2(const Vector2& vector) {
    LOG(vector.x << ", " << vector.y);
}

void SimpleExample() {
    struct Union {
        // 这个 union 是一个匿名类型，所以使用时无需通过名称访问，而是直接访问其内部变量
        // 此处的 union 只起到提供数据结构的作用
        // 如果给 union 带上名称，则外部访问时需要多套一层结构名称才能访问到，比如 u.Union.a
        union {
            float a;
            int b;
        };
    };

    Union u{};
    u.a = 2.0f;
    LOG(u.a << ", " << u.b);
}

void NormalExample() {
    // 此处只修改了 z 的值，同时只输出了 a 和 b 的值
    // 即从头到尾都只定义了 x-w 的变量，且没有输出过这些值
    // 但在 PrintVector2 方法的输出中可以看到 x-w 的初始化和变化
    // 这就是联合体的变量关联作用，即多个共享同一片内存，也可理解为将同一片内存声明为多个不同变量，类似类型双关
    Vector4 vector = { 1.0f, 2.0f, 3.0f, 4.0f };
    PrintVector2(vector.a);
    PrintVector2(vector.b);
    LOG("---------------------------------");
    vector.z = 500.0f;
    PrintVector2(vector.a);
    PrintVector2(vector.b);
}

int main() {
    // SimpleExample();
    NormalExample();

    return 0;
}