#include <iostream>
#define LOG(x) std::cout << x << std::endl

// TIP: const 修饰的是它左边的内容，如果 const 在最左边，则修饰右边的内容
// TIP: 比如 int* const 的 const 修饰 *，const int* 的 const 修饰 int
// KEY: const 实际是给编译器的一个承诺，承诺不会修改这一变量
// KEY: 这一承诺只是一个强制的编码规范，实际不会对代码的生成和处理过程带来任何影响
// 使用这一承诺只是确保编译器不出错，这一承诺是可以被绕过的（比如强制转换类型），但就无法确保编译器不出错（反而非常容易出错或崩溃）

class Entity {
    int m_X, m_Y;
    int* p_X, *p_Y;     // 如果想将多个变量都声明为指针，则每个变量都需要 * 在前修饰，否则只为 int 类型
    mutable int m_GetX_Count;    // mutable 关键字表明这个变量可以在 const 方法内进行修改
public:
    Entity(): m_X(0), m_Y(0), p_X(new int(0)), p_Y(new int(0)), m_GetX_Count(0) {}
    // 可以注意到这个函数的函数名称后使用了 const 进行修饰，const 只能修饰类内的方法，不能修饰函数
    // 这个修饰承诺该函数无法修改这个类内的变量，且这个承诺对类外的拓展也顺延有效
    // 如果需要返回指针变量，需要使用三个 const 分别承诺返回指针为常量指针常量，且不会对类内变量进行修改
    const int* const GetPX() const {
        return p_X;
    }
    int GetX() const {
        m_GetX_Count++;
        return m_X;
    }
    void SetX(const int x) {
        m_X = x;
    }
};

// 当传入变量为常量（承诺不修改），则如果我想在这个函数中使用 e.GetX() 方法，就必须确保 GetX() 方法为常量方法
void PrintX(const Entity& e) {
    // e = Entity();    // 此时此行会报错，因为 e 为常量引用，无法修改这一引用本身
    LOG(e.GetX());      // 此时，只有 GetX() 为常量方法时可以调用，否则会编译报错
    // 当形参承诺不会修改（即引入常量）时，该函数内使用的所有方法都必须承诺不会修改类内的变量
    // 所以如果使用了类内的方法，则这一方法本身也要承诺不会修改类内的变量（使用 const 做出承诺）
}

int main() {
    const int MAX_AGE = 90;         // 这里定义了一个常量值，其会被存储在内存的只读区域内，该区域的值无法被修改
    int* agePtr = (int*)&MAX_AGE;   // 这里定义了一个指针并使其指向这个常量（实际是指向内存的常量区域）
    // 需要注意：必须使用 (int*) 对常量地址进行强制转换，否则常量地址是一个 const int* 常量指针，无法被赋给非常量的普通指针
    // 原因是普通指针的值可以通过解引用被修改，但常量指针指向的只读区域无法修改值
    // 但是，这里虽然使用强制转换修改了 MAX_AGE 的地址类型并赋给 agePtr 使其可以通过编译，但无法修改 agePtr 指向的值
    // 如果试图修改 agePtr 指向的常量值，会导致（通常情况）程序崩溃或（更稳定的情况）修改无效。

    int a = 2, b = 4;
    int* normalPtr = &a;
    const int* constValue = &a;         // 常量指针，const 修饰 int，为指向常量的指针，指向的值不能修改，指针可以修改
    int* const constPtr = &a;           // 指针常量，const 修饰 *，为本身是常量的指针，指向的值可以修改，指针不能修改
    const int* const allConst = &a;     // 常量指针常量，既不能改变指向，也不能修改内容

    *constPtr = 5;      // 指针常量可以修改指向的值，但不能修改指针本身
    constValue = &b;    // 常量指针可以修改指针本身，但不能修改指向的值
    LOG("*allConst: " << *allConst);     // 常量指针常量无法修改任何内容，只能获取指针和指向的值

    int x = 8;
    // 使用引用（ & ）修改外部变量的 lambda 函数，可以直接修改外部变量
    // 这个函数创建时不捕获 x 值，而是在调用时获取 x 的引用，再根据引用获取实际值
    auto refLambda = [&]() {
        x++;
        LOG("refLambda: " << x);
    };

    // 使用值获取（ = ）外部变量的 lambda 函数，不使用 mutable，则无法修改获取的 x 的值
    // 因为获取的外部变量只是一个值的拷贝，为常量状态
    // 这个函数创建的位置（即此处）的 x 值即为捕获到的 x 值
    auto valueLambda = [=]() {
        int y = x;
        y++;
        LOG("valueLambda: " << y);
    };

    // 使用值获取（ = ）外部变量的 lambda 函数，使用 mutable，即可以在该 lambda 函数内修改获取的 x 的值
    // 因为获取的外部变量只是一个值的拷贝，为常量状态，但 mutable 修饰明确标记这个常量可以被修改，即可以修改这一常量拷贝的值
    // 但无论是否可以修改，这一值始终是一个拷贝，lambda 内的任何修改也无法应用到函数外的实际变量上
    // 这个函数创建的位置（即此处）的 x 值即为捕获到的 x 值
    auto valueMutableLambda = [=]() mutable {
        x++;
        LOG("valueMutableLambda: " << x);
    };

    refLambda(); // 调用这个 lambda 可以修改外部变量的值
    LOG("MAIN after refLambda: " << x);
    valueLambda();              // 虽然这个函数调用时 x 已经变为 9，但该函数创建时 x 为 8，所以这里传入的 x 为 8
    valueMutableLambda();       // 虽然这个函数调用时 x 已经变为 9，但该函数创建时 x 为 8，所以这里传入的 x 为 8
    LOG("MAIN after other Lambda: " << x);

    return 0;
}