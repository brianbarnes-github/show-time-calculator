#pragma once

#include "domain/AbcSong.h"
#include <string>
#include <memory>

namespace showtimecalc {
namespace interfaces {

class IAbcParser {
public:
    virtual ~IAbcParser() = default;

    virtual std::unique_ptr<domain::AbcSong> parse(const std::string& filename, const std::string& content) = 0;
};

} // namespace interfaces
} // namespace showtimecalc
