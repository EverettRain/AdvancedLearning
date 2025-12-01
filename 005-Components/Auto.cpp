#include <iostream>
#define LOG(x) std::cout << x << std::endl

std::string GetName() {
    return "Cherno";
}

struct Vector3 {
    float x, y, z;
};

class Device {};

class DeviceManager {
    std::unordered_map<std::string, std::vector<Device*>> m_Devices;
public:
    const std::unordered_map<std::string, std::vector<Device*>>& GetDevices() const {
        return m_Devices;
    }
};

int main() {
    // auto 的使用可以让 C++ 从强类型语言略微变为弱类型语言
    auto a = "Cherno";
    auto v = Vector3();
    std::string name = GetName();

    std::vector<std::string> strings;
    strings.emplace_back("Apple");
    strings.emplace_back("Orange");
    strings.emplace_back("Banana");

    // 使用传统的迭代器对 vector 数组进行遍历
    for (std::vector<std::string>::iterator it = strings.begin(); it != strings.end(); ++it) {
        std::cout << *it << std::endl;
    }

    // 使用 auto 关键字替代迭代器
    for (auto it = strings.begin(); it != strings.end(); ++it) {
        std::cout << *it << std::endl;
    }

    DeviceManager dm;
    // 传统的强类型缺点：需要超长变量类型、影响编程效率的场景
    const std::unordered_map<std::string, std::vector<Device*>>& devices = dm.GetDevices();

    // 1. 使用别名来避免出现超长变量类型
    using DeviceMap = std::unordered_map<std::string, std::vector<Device*>>;    // 较新版本的别名创建
    typedef std::unordered_map<std::string, std::vector<Device*>> DeviceMap;    // 较旧版本的别名创建
    const DeviceMap device_map& = dm.GetDevices();

    // 2. 使用 auto（最推荐使用 auto 的场景）
    const auto& device_auto = dm.GetDevices();

    return 0;
}