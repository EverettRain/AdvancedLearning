#include <iostream>
#define LOG(x) std::cout << x << std::endl

// 该脚本介绍了函数返回多个值的方法：
// 1. 使用 struct 结构体  2. 使用 std::pair  3. 使用 std::tuple 元组
// 最推荐的方法是使用结构体返回多个值

struct FunctionSource {
    std::string& vertexString;
    std::string& fragmentString;
};

std::pair<std::string, std::string> MultiReturnFunctionPair() {
    std::string vertex = "Vertex Example";
    std::string fragment = "Fragment Example";
    return std::make_pair(vertex, fragment);
}

std::tuple<std::string, std::string> MultiReturnFunctionTuple() {
    std::string vertex = "Vertex Example";
    std::string fragment = "Fragment Example";
    return std::make_tuple(vertex, fragment);
}

FunctionSource MultiReturnFunctionStruct() {
    std::string vertex = "Vertex Example";
    std::string fragment = "Fragment Example";
    return { vertex, fragment };
}

int main() {
    std::string vertex = "Initialized";
    std::string fragment = "Initialized";

    // std::pair
    const std::pair<std::string, std::string> sourcePair = MultiReturnFunctionPair();
    vertex = sourcePair.first;
    fragment = sourcePair.second;

    // std::tuple
    const std::tuple<std::string, std::string> sourceTuple = MultiReturnFunctionTuple();
    vertex = std::get<0>(sourceTuple);
    fragment = std::get<1>(sourceTuple);

    // Struct
    const FunctionSource sourceStruct = MultiReturnFunctionStruct();
    vertex = sourceStruct.vertexString;
    fragment = sourceStruct.fragmentString;

    LOG("Vertex: " << vertex);
    LOG("Fragment: " << fragment);
    return 0;
}