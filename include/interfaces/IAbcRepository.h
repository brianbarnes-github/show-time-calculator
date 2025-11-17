#pragma once

#include <string>
#include <vector>

namespace showtimecalc {
namespace interfaces {

class IAbcRepository {
public:
    virtual ~IAbcRepository() = default;

    virtual std::vector<std::string> getAbcFiles(const std::string& directory) = 0;
    virtual std::string readFile(const std::string& filepath) = 0;
};

} // namespace interfaces
} // namespace showtimecalc
