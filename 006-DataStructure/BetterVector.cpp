#include <iostream>
#define LOG(x) std::cout << x << std::endl

struct Vertex {
    float x, y, z;
    Vertex(const float x, const float y, const float z): x(x), y(y), z(z) {}
    Vertex(const Vertex& other): x(other.x), y(other.y), z(other.z) {
        LOG("Copied!");
    }
};

std::ostream& operator<<(std::ostream& stream, const Vertex& vertex) {
    stream << "(" << vertex.x << "," << vertex.y << "," << vertex.z << ")";
    return stream;
}

int main() {
    // TIP: 以下是 vector 动态数组的原始操作，效率低下，性能开销大
    // std::vector<Vertex> vertices;
    // TIP: 性能损耗来源于对象的重复拷贝操作，所以优化的目标为去除这些拷贝操作
    // TIP: 1. 动态数组每增大一次，都需要新建长度 + 1 的数组，拷贝所有元素到新数组中，再删除原数组
    // TIP: 2. 通过 Vertex(1, 2, 3) 传递一个已经创建好的对象到动态数组中，需要拷贝该对象到指定内存中
    // vertices.push_back(Vertex(1, 2, 3));     // 添加第一个元素：拷贝 1 次（对象创建 1 次）
    // vertices.push_back(Vertex(4, 5, 6));     // 添加第二个元素：拷贝 2 次（对象创建 1 次，移动已有对象 1 次）
    // vertices.push_back(Vertex(7, 8, 9));     // 添加第三个元素：拷贝 3 次（对象创建 1 次，移动已有对象 2 次）
    // TIP：即每次添加元素都会执行一个创建拷贝，以及移动所有数据已有数据的拷贝，后者的拷贝操作量会不断增加

    std::vector<Vertex> vertices;
    vertices.reserve(3);    // 重要优化：提前确定初始大小，避免每次数组增大时创建新数组时的大量拷贝操作
    // 重要优化：emplace_back 传递参数列表而不是创建好的数据对象
    // 通过传递构造函数需要的参数列表，即可直接在动态数组分配的内存中创建对象，避免将创建好的对象拷贝到数组中的性能开销
    vertices.emplace_back(1, 2, 3);
    vertices.emplace_back(4, 5, 6);
    vertices.emplace_back(7, 8, 9);

    return 0;
}