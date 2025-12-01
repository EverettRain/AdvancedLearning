#include <iostream>
#include <chrono>
#include <thread>
#define LOG(x) std::cout << x << std::endl

struct Timer {
    std::chrono::time_point<std::chrono::steady_clock> start, end;
    std::chrono::duration<float> duration{};

    Timer() {
        start = std::chrono::high_resolution_clock::now();
    }

    ~Timer() {
        end = std::chrono::high_resolution_clock::now();
        duration = end - start;
        const float ms = duration.count() * 1000.0f;
        LOG("Timer Duration: " << ms << "ms");
    }
};

void NormalUsage() {
    using namespace std::literals::chrono_literals;

    auto start = std::chrono::high_resolution_clock::now();
    std::this_thread::sleep_for(1s);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<float> duration = end - start;
    LOG("Duration:" << duration.count() << "s");
}

void Function() {
    Timer timer;
    for (int i = 0; i < 100; i++) {
        LOG("Hello");
    }
}

int main() {
    Function();

    return 0;
}