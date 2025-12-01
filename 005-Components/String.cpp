#include <iostream>
#include <string>
#define LOG(x) std::cout << x << std::endl

// 这里传入的参数不是 std::string 而是 const std::string&
// 因为如果直接传入字符串，则这个函数在调用时会将传入的字符串进行拷贝，再将这个拷贝传入函数
// 这样函数内的操作就不会影响原字符串，但依旧可以得到字符串的内容
// 但实际上字符串的拷贝是非常慢且性能开销巨大的，如果程序内字符串操作过多，很容易造成性能瓶颈
// 所以我们使用 & 传入引用，可以避免调用时进行拷贝操作，极大减小性能损耗
// 但传入引用意味着我们可以在其他地方修改原字符串，所以增加 const 承诺这个函数不会对原字符串进行修改
void PrintString(const std::string& string) {
    LOG(string);
}

int main() {
    // UTF-8 编码下字符占用 1 个字节，共有 2^8 = 256 种不同字符类型
    // UTF-16 编码下字符占用 2 个字节，共有 2^16 = 65536 种不同类型
    // 下面定义的字符串 Cherno 实际上占用七个字节，包含六个字母和一个终止符 \0 (ASCII 中为 0)
    // 终止符用于标识该字符串在何处结束，用于辅助 cout 输出，当指针指向终止符时结束输出
    char name[7] = "Cherno";
    const char* charstr = "Cherno!";
    LOG("Length of charstr: " << strlen(charstr));
    LOG(name);

    // 上面和以前常用的 const char* 为 C 风格字符串，C++ 应该使用 std::string
    // std::string 支持使用 size() 等内部函数来快捷获取信息，否则需要使用 C 风格函数 strlen(x)
    std::string str = "Cherno!";
    LOG("Length of str: " << str.size());
    LOG(str);

    // std::string 同样是 const char* 指针数组，所以不可以在初始化时将两个字符串相加（二者均为常量）
    // 但是初始化完成后可以对字符串进行 += 操作（因为这个运算符已经在 string 库内重载并支持将两个指针相加）
    // 或者可以像下面这样将其中一个字符串数组变为拷贝，再进行相加
    std::string newstr = std::string("Cherno") + " Hello!";
    bool contains = newstr.find("no") != std::string::npos;
    LOG(contains);
    newstr += " My friend!";
    LOG(newstr);

    // 下面是五种不一样的 char 类型，主要区别是占用的内存空间不同
    const char* name1 = "Cherno";           // char 是最基本的类型，占用一个字节（8 bits）
    const char8_t* name2 = u8"Cherno";      // char8_t 相同，部分编译器当 char 字符串加上 u8 前缀时自动转为 char8_t
    const wchar_t* name3 = L"Cherno";       // wchar_t 占用由系统和编译器决定，Windows 为 2 字节，macOS 与 Linux 为 4 字节
    const char16_t* name4 = u"Cherno";      // char16_t 占用两个字节（16 bits）
    const char32_t* name5 = U"Cherno";      // char32_t 占用四个字节（32 bits）

    // 引入命名空间，包含字符串前后缀等运算符
    using namespace std::string_literals;

    // 这个字符串使用了多类前后缀，简化了前面 newstr 的初始化相加流程
    // 字符串的后缀 s 是一个重载的运算符，其实现的内容类似于上面的 std::string()，但功能更多
    // 字符串的前缀表明这个字符串由 char32_t 字符组成，所以需要使用 u32string 字符串存储
    std::u32string name0 = U"Cherno"s + U"Add";

    // 通过前缀 R 和字符串内部括号标识后的字符串，编译器会自动检测换行，无需手动添加换行符
    // R 表示原始字符串 Raw
    const char* example = R"(This the first line words.
And this is the second line words.
This is the second line words.
This is the final line)";
    LOG(example);

    // 需要注意的是：C 风格字符串在内存中始终存储于只读区域，永远不要修改其值
    // 比如下面的代码创建了一个字符串指针，然后试图修改该字符串的值
    // 部分编译器无法通过这个修改值的部分，因为这行代码试图修改一个指向常量的指针
    // 甚至有的编译器无法通过创建 ex 的语句，而是强行规定必须使用 const char* 来确保不会修改这个字符串指针
    // 下面的语句或许可以通过 Release 的编译和构建，但无法实现修改字符串的功能
    // 因为赋值操作只能获取到在内存中只读区域的 ex 字符串的拷贝，随后修改这个拷贝，这无法改变原字符串
    char* ex = "Avalonia";
    ex[2] = 'c';

    return 0;
}