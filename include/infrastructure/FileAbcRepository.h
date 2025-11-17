#pragma once

#include "interfaces/IAbcRepository.h"

namespace showtimecalc {
namespace infrastructure {

class FileAbcRepository : public interfaces::IAbcRepository {
public:
    std::vector<std::string> getAbcFiles(const std::string& directory) override;
    std::string readFile(const std::string& filepath) override;
};

} // namespace infrastructure
} // namespace showtimecalc
