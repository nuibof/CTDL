#include <iostream>

#include "core/Core.hpp"

int main() {
    const core::Info info = core::getInfo();
    std::cout << info.projectName << " (" << info.cppStandard << ") - Console scaffold ready.\n";
    return 0;
}
