#include "Engine.h"
#include <stdexcept>

void Engine::registerCommand(ICommand* command, const std::string& name) {
    commands[name] = command;
}

void Engine::execute(
    const std::string& name,
    const std::unordered_map<std::string, int>& args
) {
    auto it = commands.find(name);
    if (it == commands.end()) {
        throw std::invalid_argument("Command not found: " + name);
    }
    it->second->execute(args);
}
