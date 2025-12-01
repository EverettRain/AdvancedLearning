#include <iostream>
#define LOG(x) std::cout << x << std::endl

struct Vector2 {
    float x, y;
    Vector2(const float xa, const float ya): x(xa), y(ya) {}

    // 传统的自定义类运算方式：使用运算函数 Add() Multiply()
    Vector2 Add(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }
    Vector2 Multiply(const Vector2& other) const {
        Vector2 result = operator*(other);      // 这里调用了重载运算符的函数 operator*()
        return *this * other;
    }

    // C++ 支持重载运算符以支持自定义类的运算
    // 实际上是定义了两个函数 operator+() operator*() 这两个函数是可以调用的！
    // 即重载运算符的语法本身就是一个函数，这个函数也可以被正常调用
    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }
    Vector2 operator*(const Vector2& other) const {
        return Vector2(x * other.x, y * other.y);
    }

    bool operator==(const Vector2& other) const {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Vector2& other) const {
        return !(*this == other);
    }

    void Print() const {
        LOG("(" << x << "," << y << ")");
    }
};

// 为了正常输出自定义类的内容，左移运算符 << 也支持重载，返回类型为 std::ostream
std::ostream& operator<<(std::ostream& stream, const Vector2& vector2) {
    stream << "(" << vector2.x << "," << vector2.y << ")";
    return stream;
}

int main() {
    Vector2 position(2.2f, 4.5f);
    Vector2 speed(3.0f, 4.0f);
    Vector2 powerup(1.1f, 1.1f);

    // 下面的 result1 使用方法链调用计算，计算顺序恒为从左向右，依次利用上一级的计算结果参加下一级的计算
    // result2 使用传统的运算优先级进行计算，需要使用方法的嵌套
    Vector2 result1 = speed.Multiply(powerup).Add(position);
    Vector2 result2 = position.Add(speed.Multiply(powerup));
    // 而 result3 和 result4 使用重载的运算符进行计算，简化代码的同时提高可读性
    // 且重载的运算符依旧保留其原本的运算优先级，即先计算乘除再计算加减
    Vector2 result3 = position + speed * powerup;
    Vector2 result4 = position + speed * powerup;

    // 这里的 result1 和 result2 使用传统的 Print 方法打印类内的内容
    LOG("Result1: "); result1.Print();
    LOG("Result2: "); result2.Print();
    std::cout << std::endl;
    // 而这里的 result3 使用重载后的左移运算符 << 直接按照指定格式流式输出自身
    LOG("Result3: " << result3);
    // 这里的比较使用了重载的比较运算符 == 和三元运算符
    LOG("Result3 equals to Result4: " << (result3 == result4 ? "True" : "False"));

    return 0;
}