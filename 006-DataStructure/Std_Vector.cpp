#include <iostream>
#include <vector>
#define LOG(x) std::cout << x << std::endl

struct Vertex {
    float x, y, z;
};

std::ostream& operator<<(std::ostream& stream, const Vertex& vertex) {
    stream << "(" << vertex.x << "," << vertex.y << "," << vertex.z << ")";
    return stream;
}

int main() {
    std::vector<Vertex> vertices;
    // 使用 push_back() 来向动态数组的末尾添加数据，类似 C# 的 Add()
    vertices.push_back({1, 2, 3});
    vertices.push_back({4, 5, 6});
    vertices.push_back({7, 8, 9});

    // 使用传统 for 循环依次输出动态数组特定索引位置的元素
    // 这里由于 Vertex 的 << 运算符已经重载所以可以直接添加到 cout 输出流中
    for (int i = 0; i < vertices.size(); i++) {
        LOG(vertices[i]);
    }

    // 使用 erase() 移除特定索引位置的数据元素，类似 C# 的 RemoveAt()
    // 注意到 erase 函数传入的变量和返回值均是 iterator 迭代器，所以不能直接传入 int 类型的索引 index
    // 需要使用其自带的迭代器加上偏移量来选择需要去除的索引，即使用 begin() 返回的 0 偏移量加上指定偏移位数
    vertices.erase(vertices.begin() + 1);
    LOG("Erasing...");

    // 此处类似 foreach 迭代器操作，但要注意使用 & 引用避免出现拷贝
    for (Vertex& v : vertices) {
        LOG(v);
    }

    return 0;
}