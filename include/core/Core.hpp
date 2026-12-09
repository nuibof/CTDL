#pragma once

#include <string>

namespace core {

struct Info {
    std::string projectName;
    std::string cppStandard;
};

Info getInfo();

} // namespace core
