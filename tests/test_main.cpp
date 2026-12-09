#include <iostream>

#include "core/Core.hpp"

int main() {
    const core::Info info = core::getInfo();
    if (info.projectName != "CTDL" || info.cppStandard != "C++17") {
        std::cerr << "Core smoke check failed.\n";
        return 1;
    }

    std::cout << "[PASS] Core smoke check: " << info.projectName << '\n';
    return 0;
}
