#include <iostream>
#include <any>

#include "Engine.h"
#include "Wrapper.h"
#include "Subject.h"
#include "StringOps.h"

int main() {
    Engine engine;

    Subject subj;

    DefaultArgs intDefaults;
    intDefaults["arg1"] = 0;
    intDefaults["arg2"] = 0;

    Wrapper<Subject, int, int, int> intWrapper(
        &subj,
        &Subject::f3,
        intDefaults
    );

    engine.registerCommand(&intWrapper, "sum");

    DefaultArgs intArgs;
    intArgs["arg1"] = 4;
    intArgs["arg2"] = 5;

    std::any intResult = engine.execute("sum", intArgs);
    std::cout << "sum result: "
        << std::any_cast<int>(intResult)
        << std::endl;


    StringOps ops;

    DefaultArgs concatDefaults;
    concatDefaults["a"] = std::string{};
    concatDefaults["b"] = std::string{};

    Wrapper<StringOps, std::string, std::string, std::string> concatWrapper(
        &ops,
        &StringOps::concat,
        concatDefaults
    );

    engine.registerCommand(&concatWrapper, "concat");

    DefaultArgs concatArgs;
    concatArgs["a"] = std::string("Hello, ");
    concatArgs["b"] = std::string("world!");

    std::any concatResult = engine.execute("concat", concatArgs);
    std::cout << "concat result: "
        << std::any_cast<std::string>(concatResult)
        << std::endl;


    DefaultArgs upperDefaults;
    upperDefaults["s"] = std::string{};

    Wrapper<StringOps, std::string, std::string> upperWrapper(
        &ops,
        &StringOps::toUpper,
        upperDefaults
    );

    engine.registerCommand(&upperWrapper, "toUpper");

    DefaultArgs upperArgs;
    upperArgs["s"] = std::string("cpp is powerful");

    std::any upperResult = engine.execute("toUpper", upperArgs);
    std::cout << "upper result: "
        << std::any_cast<std::string>(upperResult)
        << std::endl;

    return 0;
}
