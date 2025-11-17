#include "ui/ConsoleUI.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

namespace showtimecalc {
namespace ui {

ConsoleUI::ConsoleUI(std::shared_ptr<services::ShowTimeCalculator> calculator)
    : calculator_(calculator) {}

int ConsoleUI::run(int argc, char* argv[]) {
    CommandLineArgs args = parseArgs(argc, argv);

    if (args.showHelp) {
        showHelp();
        return 0;
    }

    if (args.directory.empty()) {
        showError("Error: Directory path is required");
        showHelp();
        return 1;
    }

    try {
        auto result = calculator_->calculate(args.directory, args.paddingSeconds, args.introSeconds);
        displayResult(result, args.verbose);
        return 0;
    } catch (const std::exception& e) {
        showError(std::string("Error: ") + e.what());
        return 1;
    }
}

CommandLineArgs ConsoleUI::parseArgs(int argc, char* argv[]) {
    CommandLineArgs args;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            args.showHelp = true;
        } else if (arg == "--verbose" || arg == "-v") {
            args.verbose = true;
        } else if (arg == "--pad" || arg == "-p") {
            if (i + 1 < argc) {
                args.paddingSeconds = std::stoi(argv[++i]);
            }
        } else if (arg == "--intro" || arg == "-i") {
            if (i + 1 < argc) {
                args.introSeconds = std::stoi(argv[++i]);
            }
        } else if (arg[0] != '-') {
            // First non-option argument is the directory
            if (args.directory.empty()) {
                args.directory = arg;
            }
        }
    }

    return args;
}

void ConsoleUI::showHelp() {
    std::cout << "Show Time Calculator - Calculate total duration of ABC music files\n\n";
    std::cout << "Usage:\n";
    std::cout << "  show-time-calculator <directory> [OPTIONS]\n\n";
    std::cout << "Arguments:\n";
    std::cout << "  <directory>        Path to directory containing .abc files (required)\n\n";
    std::cout << "Options:\n";
    std::cout << "  --pad, -p <sec>    Seconds of padding between songs (default: 0)\n";
    std::cout << "  --intro, -i <sec>  Seconds to add at the beginning (default: 0)\n";
    std::cout << "  --verbose, -v      Show detailed breakdown of each song\n";
    std::cout << "  --help, -h         Show this help message\n\n";
    std::cout << "Examples:\n";
    std::cout << "  show-time-calculator ./abc-files\n";
    std::cout << "  show-time-calculator ./abc-files --pad 5 --intro 10\n";
    std::cout << "  show-time-calculator ./abc-files --pad 5 --intro 10 --verbose\n";
}

void ConsoleUI::showError(const std::string& message) {
    std::cerr << message << std::endl;
}

void ConsoleUI::displayResult(const services::ShowTimeResult& result, bool verbose) {
    if (verbose) {
        std::cout << "\n=== Show Time Calculation ===\n\n";

        if (result.intro.getTotalSeconds() > 0) {
            std::cout << "Intro: " << result.intro.toString() << "\n\n";
        }

        std::cout << "Songs:\n";
        std::cout << std::string(80, '-') << "\n";

        int successCount = 0;
        for (const auto& song : result.songs) {
            if (song.parsed) {
                successCount++;
                std::cout << std::setw(3) << successCount << ". ";
                std::cout << song.title << "\n";
                std::cout << "     Duration: " << song.duration.toString();
                std::cout << " (" << song.duration.toDetailedString() << ")\n";

                if (successCount > 1 && result.padding.getTotalSeconds() > 0) {
                    std::cout << "     (includes " << result.padding.getTotalSeconds()
                              << "s padding)\n";
                }
            } else {
                std::cout << "  [SKIPPED] " << song.filename << "\n";
                std::cout << "     Warning: " << song.errorMessage << "\n";
            }
        }

        std::cout << std::string(80, '-') << "\n";
        std::cout << "\nSummary:\n";
        std::cout << "  Songs processed: " << result.songCount << " / " << result.songs.size() << "\n";
        if (result.padding.getTotalSeconds() > 0) {
            std::cout << "  Padding: " << result.padding.getTotalSeconds()
                      << "s between songs\n";
        }
        std::cout << "  Total Time: " << result.totalDuration.toString() << "\n";
    } else {
        // Show warnings for skipped files
        bool hasWarnings = false;
        for (const auto& song : result.songs) {
            if (!song.parsed) {
                if (!hasWarnings) {
                    std::cerr << "\nWarnings:\n";
                    hasWarnings = true;
                }
                std::cerr << "  [SKIPPED] " << song.filename << ": "
                          << song.errorMessage << "\n";
            }
        }

        if (hasWarnings) {
            std::cout << "\n";
        }

        std::cout << "Total: " << result.totalDuration.toString() << "\n";
    }
}

} // namespace ui
} // namespace showtimecalc
