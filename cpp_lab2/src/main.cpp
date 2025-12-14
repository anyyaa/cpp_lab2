#include "Engine.h"
#include "Wrapper.h"
#include "Subject.h"
#include <iostream>

int main() {
    Subject subj;
    Engine engine;

    DefaultArgs defaults;
    defaults["arg1"] = 0;
    defaults["arg2"] = 0;

    Wrapper<Subject, int, int, int> wrapper(
        &subj,
        &Subject::f3,
        defaults
    );

    engine.registerCommand(&wrapper, "command1");

    DefaultArgs callArgs;
    callArgs["arg1"] = 4;
    callArgs["arg2"] = 5;

    engine.execute("command1", callArgs);

    return 0;
}
