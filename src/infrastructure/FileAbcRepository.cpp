#include "infrastructure/FileAbcRepository.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <stdexcept>

namespace showtimecalc {
namespace infrastructure {

std::vector<std::string> FileAbcRepository::getAbcFiles(const std::string& directory) {
    std::vector<std::string> files;

    if (!std::filesystem::exists(directory)) {
        throw std::runtime_error("Directory does not exist: " + directory);
    }

    if (!std::filesystem::is_directory(directory)) {
        throw std::runtime_error("Path is not a directory: " + directory);
    }

    for (const auto& entry : std::filesystem::directory_iterator(directory)) {
        if (entry.is_regular_file()) {
            std::string filename = entry.path().filename().string();
            // Only include .abc files, exclude Zone.Identifier files
            if (entry.path().extension() == ".abc" &&
                filename.find("Zone.Identifier") == std::string::npos) {
                files.push_back(entry.path().string());
            }
        }
    }

    return files;
}

std::string FileAbcRepository::readFile(const std::string& filepath) {
    std::ifstream file(filepath);

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }

    std::ostringstream content;
    content << file.rdbuf();

    return content.str();
}

} // namespace infrastructure
} // namespace showtimecalc
