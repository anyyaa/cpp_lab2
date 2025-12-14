#pragma once
#ifndef ICOMMAND_H
#define ICOMMAND_H

#include <unordered_map>
#include <string>

class ICommand {
public:
    virtual ~ICommand() = default;

    virtual void execute(
        const std::unordered_map<std::string, int>& args
    ) = 0;
};

#endif
