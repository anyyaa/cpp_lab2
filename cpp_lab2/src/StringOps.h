#pragma once
#ifndef STRINGOPS_H
#define STRINGOPS_H

#include <string>
#include <algorithm>

class StringOps {
public:
    std::string concat(std::string a, std::string b) {
        return a + b;
    }

    std::string toUpper(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return std::toupper(c); });
        return s;
    }
};

#endif
