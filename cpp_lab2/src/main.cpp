#include <iostream>
#include "Engine.h"

class DummyCommand : public ICommand {
public:
    void execute(const std::unordered_map<std::string, int>& args) override {
        std::cout << "Dummy command executed\n";
    }
};

int main() {
    Engine engine;
    DummyCommand cmd;

    engine.registerCommand(&cmd, "test");
    engine.execute("test", {});

    return 0;
}
