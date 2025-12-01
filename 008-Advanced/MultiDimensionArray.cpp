#include <iostream>
#define LOG(x) std::cout << x << std::endl

void NormalUsage() {
    // 二维数组的传统创建方法
    int** array2d = new int*[50];
    for (int i = 0; i < 50; i++) {
        array2d[i] = new int[50];
    }

    array2d[0][0] = 0;

    // 三维数组的传统创建方法
    int*** array3d = new int**[50];
    for (int i = 0; i < 50; i++) {
        array3d[i] = new int*[50];
        for (int j = 0; j < 50; j++) {
            array3d[i][j] = new int[50];
            // int** ptr = array3d[i];
            // ptr[j] = new int[50];
        }
    }

    array3d[0][0][0] = 0;

    for (int i = 0; i < 50; i++) {
        delete[] array2d[i];
    }
    delete[] array2d;

    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            delete[] array3d[i][j];
        }
    }
    delete[] array3d;

    // 下面的方法无法完全清除该多维数组，依旧有内存泄露风险
    // delete[] array2d;
    // delete[] array3d;
}

void MemoryTest() {
    // 传统的多维数组创建存在一个问题：内存碎片问题
    // 即创建的指针数组和指针各自指向的数组并不存在于一个连续的内存缓冲区内
    // 比如下面的二维数组并没有在一行中存储 25 个整数，而是创建了 5 个单独的缓冲区，每个缓冲区再存储 5 个整数
    // 所以在遍历数组时，在不同指针指向的数组之间切换（即跳到下一组整数数组）时，必须跳转到内存中的另一个位置读写数据
    // 这会导致 cache miss 缓存不命中，会在读写时造成性能开销，比只分配一个一维数组要慢得多
    int** array2d = new int*[5];
    for (int i = 0; i < 5; i++) {
        array2d[i] = new int[5];
    }

    for (int i = 0; i < 5; i++) {
        delete[] array2d[i];
    }
    delete[] array2d;

    // 优化：将二维数组存储的变量转移到一维数组中
    int** grid = new int*[5];
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            grid[x][y] = 2;
        }
    }

    for (int i = 0; i < 5; i++) {
        delete[] grid[i];
    }
    delete[] grid;

    // 可以优化为以下的一维数组：牺牲可读性提高性能
    // 尽可能避免使用多维数组，即使需要存储类似 bitmap 类图之类的多维数据，也应尽可能存储在一维数组中
    int* array = new int[5 * 5];

    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            // 此处依旧通过 y 变量增加行数
            // 即 y 每增加 1 就向前跳 5 个元素，等同于网格数组前跳一行
            array[x + y * 5] = 2;
        }
    }

    delete[] array;
}

int main() {
    MemoryTest();

    return 0;
}