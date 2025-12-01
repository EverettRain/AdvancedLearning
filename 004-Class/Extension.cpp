#include <iostream>
#define LOG(x) std::cout << x << std::endl;

struct Vector3 {
    float x, y, z;
    void Print() const {
        LOG("(" << x << ", " << y << ", " << z << ")");
    }
};

class Entity {
public:
    Vector3 transform { 0.0f, 0.0f, 0.0f };
    float speed = 1.0f;
    Entity() { speed = 1.0f; transform.x = transform.y = transform.z = 0.0f; }
    Entity(const float xa, const float ya, const float za, const float spa):
        transform(xa, ya, za), speed(spa) {}
    void Move(const float x, const float y, const float z) {
        transform.x += x;
        transform.y += y;
        transform.z += z;
    }
};

class Player : public Entity {
public:
    const char* Name{};
    Player(const char* name): Name(name) {}
    void PrintName() const {
        LOG(Name);
    }
};

int main() {
    Entity e;
    LOG(sizeof(e));
    Player player("Hyper");
    LOG(sizeof(player));
    player.PrintName();
    player.transform.Print();
    player.Move(1.0f,2.0f,3.0f);
    player.transform.Print();
    return 0;
}