#include <iostream>
#include <array>
#define LOG(x) std::cout << x << std::endl

template<typename T, size_t N>
void PrintArray(const std::array<T, N>& data) {
    for (int i = 0; i < N; i++) {
        std::cout << data[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    const std::array<int, 5> data = {1, 2, 3, 4, 5};
    PrintArray(data);

    return 0;
}