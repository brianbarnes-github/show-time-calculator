#pragma once

#include "services/ShowTimeCalculator.h"
#include <memory>
#include <string>
#include <vector>

namespace showtimecalc {
namespace ui {

struct CommandLineArgs {
    std::string directory;
    int paddingSeconds = 0;
    int introSeconds = 0;
    bool verbose = false;
    bool showHelp = false;
};

class ConsoleUI {
public:
    explicit ConsoleUI(std::shared_ptr<services::ShowTimeCalculator> calculator);

    int run(int argc, char* argv[]);

private:
    CommandLineArgs parseArgs(int argc, char* argv[]);
    void showHelp();
    void showError(const std::string& message);
    void displayResult(const services::ShowTimeResult& result, bool verbose);

    std::shared_ptr<services::ShowTimeCalculator> calculator_;
};

} // namespace ui
} // namespace showtimecalc
