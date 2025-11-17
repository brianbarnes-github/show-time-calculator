#pragma once

#include "domain/Duration.h"
#include "domain/AbcSong.h"

namespace showtimecalc {
namespace interfaces {

class IDurationCalculator {
public:
    virtual ~IDurationCalculator() = default;

    virtual domain::Duration calculate(const domain::AbcSong& song) = 0;
};

} // namespace interfaces
} // namespace showtimecalc
