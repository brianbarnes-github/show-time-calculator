#pragma once

#include "interfaces/IAbcRepository.h"
#include "interfaces/IAbcParser.h"
#include "domain/Duration.h"
#include <memory>
#include <vector>
#include <string>

namespace showtimecalc {
namespace services {

struct SongResult {
    std::string filename;
    std::string title;
    domain::Duration duration;
    bool parsed;
    std::string errorMessage;
};

struct ShowTimeResult {
    std::vector<SongResult> songs;
    domain::Duration totalDuration;
    domain::Duration intro;
    domain::Duration padding;
    int songCount;
};

class ShowTimeCalculator {
public:
    ShowTimeCalculator(
        std::shared_ptr<interfaces::IAbcRepository> repository,
        std::shared_ptr<interfaces::IAbcParser> parser
    );

    ShowTimeResult calculate(
        const std::string& directory,
        int paddingSeconds = 0,
        int introSeconds = 0
    );

private:
    std::shared_ptr<interfaces::IAbcRepository> repository_;
    std::shared_ptr<interfaces::IAbcParser> parser_;
};

} // namespace services
} // namespace showtimecalc
