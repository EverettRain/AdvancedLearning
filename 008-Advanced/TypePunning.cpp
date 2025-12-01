#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 类型双关看似复杂，其实就是强调一件事：我们可以用不同的方式解析同一段内存，从而得到不同的结果，类型只是我们约定的解析内存的方式

// 由于该结构体中只有两个 int 类型变量，所以其在内存中只占用 8 字节空间
// 即只存储这两个变量，不存储任何关于结构体的其他信息
struct Entity {
    int x, y;
    int* GetPosition() {
        return &x;
    }
};

void CrazyWork() {
    int a = 50;
    // 此处使用强制类型转换，导致内存中存储的实际值不为 32
    double value = a;
    // 此处直接将 int 类型变量强制转换为 double
    // 导致 double 读取 int 时多读取了 4 字节的内存，输出为异常数据
    double value1 = *(double*)&a;
    LOG(value);
    LOG(value1);
}

void NormalWork() {
    Entity e = { 5, 8 };
    int* position = (int*)&e;

    // 实际开发中不会出现下面这样的代码
    // 这一行代码直接读取了 Entity 实例在内存中的地址，即两个 int 变量的前一个变量地址
    // 随后将地址转变为 char 指针类型，长度变为 1 个字节，自增 4 个字节获取到存储在 x 地址后的 int 值，即 y 的值
    // 再将该指针转换为 int 类型指针，长度变为 4 个字节，获取到内存中完整的 y 值，解引用得到该值
    int y = *(int*)((char*)&e + 4);
    LOG(y);

    LOG(position[0] << ", " << position[1]);

    // 这里的操作方式也和上面类似，但此处是直接通过类内方法获取到第一个变量的地址，更加简单合理
    int* positions = e.GetPosition();
    LOG(positions[0] << ", " << positions[1]);
}

int main() {
    // CrazyWork();
    NormalWork();

    return 0;
}