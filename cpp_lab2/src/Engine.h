#pragma once
#ifndef ENGINE_H
#define ENGINE_H

#include <string>
#include <unordered_map>
#include "ICommand.h"

class Engine {
private:
    std::unordered_map<std::string, ICommand*> commands;

public:
    void registerCommand(ICommand* command, const std::string& name);
    void execute(
        const std::string& name,
        const std::unordered_map<std::string, int>& args
    );
};

#endif
