#ifndef ENGINE_H
#define ENGINE_H

#include <unordered_map>
#include <string>
#include <any>
#include "Wrapper.h"

class Engine {
private:
    std::unordered_map<std::string, WrapperBase*> commands;

public:
    void registerCommand(WrapperBase* command, const std::string& name) {
        commands[name] = command;
    }

    std::any execute(const std::string& name, const DefaultArgs& args) {
        auto it = commands.find(name);
        if (it == commands.end()) {
            throw std::invalid_argument("Command not found: " + name);
        }
        return it->second->execute(args);
    }
};

#endif
