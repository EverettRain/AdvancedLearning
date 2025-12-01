#include <iostream>
#include <memory>
#define LOG(x) std::cout << x << std::endl

class Entity {
public:
    Entity() {
        LOG("Entity Created!");
    }
    ~Entity() {
        LOG("Entity Destroyed!");
    }
    void Print() const {}
};

int main() {
    // 下面是一个三层作用域，最外层创建了 weak_ptr 智能指针，中间为 shared_ptr，内层为 unique_ptr
    // unique_ptr 为跳出作用域即自动销毁，且无法被复制（避免出现指向已经被销毁内存区域的野智能指针）
    // shared_ptr 会在内存中创建一个块来存储引用计数，该指针可以被复制
    //            每增加一个引用该指针的对象时增加引用计数，当引用计数为 0 时销毁指针
    // weak_ptr   也可以被复制，此智能指针可以引用 shared_ptr 但不增加后者的引用计数
    {
        std::weak_ptr<Entity> weakPtr;
        {
            std::shared_ptr<Entity> sharedPtr;
            {
                std::unique_ptr<Entity> entity = std::make_unique<Entity>();  // 创建 Entity1
                std::shared_ptr<Entity> e0 = std::make_shared<Entity>();      // 创建 Entity2
                sharedPtr = e0;    // 引用计数: 2 (e0 + sharedPtr)
                weakPtr = e0;      // weak_ptr 不增加引用计数，仍为 2
                entity->Print();
            }
            // unique_ptr 的 Entity1 在此处销毁
            // e0 在此处析构，引用计数: 2->1 (只剩sharedPtr)
            // Entity2 对象仍然存在！
            sharedPtr->Print();  // 正常执行，对象还在
        }
        // sharedPtr 在此处析构，引用计数: 1->0
        // Entity2 对象在此处被销毁！
        // weakPtr 仍然存在，但指向的对象已被销毁（变为expired状态）
    }
    // weakPtr在此处析构

    return 0;
}