#include <iostream>
#include <thread>
#define LOG(x) std::cout << x << std::endl

// 线程之间共享该全局静态变量
static bool s_Finished = false;

void DoWork() {
    // 引入该命名空间可以使用 1s 等自然语言来描述时间
    // 同时该命名空间的生命周期只有该 DoWork 函数，超出该空间即失效
    using namespace std::literals::chrono_literals;

    // 使用 this_thread::get_id() 来获得运行此行代码的线程的 ID
    // 由于该函数并不运行在主线程上，所以输出值与主线程的 ID 并不相同
    LOG("Started Thread ID: " << std::this_thread::get_id());

    while (!s_Finished) {
        LOG("Working...");
        std::this_thread::sleep_for(1s);
    }
}

int main() {
    // 这里实际上是通过传入一个函数指针构造了一个 worker 对象
    std::thread worker(DoWork);

    std::cin.get();
    s_Finished = true;
    LOG("Working Finished");
    LOG("Current Thread ID: " << std::this_thread::get_id());

    worker.join();

    std::cin.get();
    return 0;
}