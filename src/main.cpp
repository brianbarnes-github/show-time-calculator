#include "ui/ConsoleUI.h"
#include "services/ShowTimeCalculator.h"
#include "services/AbcParser.h"
#include "infrastructure/FileAbcRepository.h"
#include <memory>

int main(int argc, char* argv[]) {
    // Dependency injection setup
    auto repository = std::make_shared<showtimecalc::infrastructure::FileAbcRepository>();
    auto parser = std::make_shared<showtimecalc::services::AbcParser>();

    auto showTimeCalculator = std::make_shared<showtimecalc::services::ShowTimeCalculator>(
        repository,
        parser
    );

    auto ui = std::make_shared<showtimecalc::ui::ConsoleUI>(showTimeCalculator);

    return ui->run(argc, argv);
}
