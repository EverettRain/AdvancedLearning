#include <iostream>
#define LOG(x) std::cout << x << std::endl

class String {
    char* m_buffer;
    unsigned int m_Size;
public:
    // 构造函数，使用 memcpy 实现深拷贝内存中 char 数组内的每个值到 m_buffer 的内存空间中
    String(const char* string) {
        m_Size = strlen(string);
        m_buffer = new char[m_Size + 1];
        memcpy(m_buffer, string, m_Size);
        m_buffer[m_Size] = 0;
    }
    // 拷贝构造函数，重写其原本的拷贝构造函数实现可以深拷贝传入的 String 字符串
    // 如果使用默认拷贝构造函数，只会执行浅拷贝，即下面的注释代码：
    // CODE: String(const String& other): m_buffer(other.m_buffer), m_Size(other.m_Size) {}
    // 这样拷贝实际上只获取了 other 的 m_buffer 的内存地址并存到自己的 m_buffer 中
    // 此时就会造成两者的 m_buffer 指向同一块内存：修改其中一个字符串就会同时修改，程序结束会 delete 这个内存块两次造成崩溃
    // 所以手动通过 memcpy 执行深拷贝（手动创建新 m_buffer 并只拷贝 char 数组的值），避免出现上面的情况
    String(const String& other): m_Size(other.m_Size) {
        LOG("Copied String!");
        m_buffer = new char[m_Size + 1];
        memcpy(m_buffer, other.m_buffer, m_Size + 1);
    }
    // 手动实现析构函数内的堆上变量销毁，避免内存泄漏
    ~String() {
        delete[] m_buffer;
    }

    // 重载 [] 操作符实现可以返回字符串指定位数的字符
    // 注意这里使用 const 修饰方法名称，是因为这个方法不会修改类内成员
    // 但外部通过这个方法获取到的字符是可以修改内部成员的（方法最开头没有使用 const 修饰，且传递的是引用）
    char& operator[](unsigned int index) const {
        return m_buffer[index];
    }

    // 在类内通过声明标记的友元函数可以在类外访问到类内的 private 私有变量
    friend std::ostream& operator<<(std::ostream& stream, const String& string);
};

std::ostream& operator<<(std::ostream& stream, const String& string) {
    stream << string.m_buffer;
    return stream;
}

// 总是传入 const + 引用 而不是复制字符串的值，无论是自定义字符串还是标准库字符串
// 虽然在极少数情况下复制的速度快于引用，但绝大多数情况不要使用复制字符串
void PrintString(const String& string) {
    LOG(string);
}

int main() {
    // 下面这行代码实际上发生了隐式转换，使用 char[7] 字符串隐式构造出一个 String 对象
    String string = "Cherno";
    // 下面这行代码使用了拷贝构造函数，因为识别到传入的为另一个 String 对象
    String second = string;
    // 可以通过重载的 [] 获取指定位置的字符并加以修改
    string[2] = 'a';
    PrintString(string);
    PrintString(second);

    return 0;
}