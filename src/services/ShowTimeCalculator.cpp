#include "services/ShowTimeCalculator.h"
#include <algorithm>

namespace showtimecalc {
namespace services {

ShowTimeCalculator::ShowTimeCalculator(
    std::shared_ptr<interfaces::IAbcRepository> repository,
    std::shared_ptr<interfaces::IAbcParser> parser
) : repository_(repository), parser_(parser) {}

ShowTimeResult ShowTimeCalculator::calculate(
    const std::string& directory,
    int paddingSeconds,
    int introSeconds
) {
    ShowTimeResult result;
    result.intro = domain::Duration(introSeconds);
    result.padding = domain::Duration(paddingSeconds);
    result.songCount = 0;

    // Get all ABC files
    std::vector<std::string> files = repository_->getAbcFiles(directory);

    // Sort files alphabetically
    std::sort(files.begin(), files.end());

    domain::Duration totalDuration = result.intro;

    for (const auto& filepath : files) {
        SongResult songResult;
        songResult.filename = filepath;
        songResult.parsed = false;

        try {
            // Read file content
            std::string content = repository_->readFile(filepath);

            // Parse ABC content
            auto song = parser_->parse(filepath, content);

            if (!song || !song->isValid()) {
                songResult.errorMessage = "Invalid ABC format or missing duration in title";
                result.songs.push_back(songResult);
                continue;
            }

            // Get duration directly from song (parsed from title)
            songResult.duration = domain::Duration(song->getDurationSeconds());
            songResult.title = song->getTitle();
            songResult.parsed = true;

            // Add to total
            totalDuration += songResult.duration;
            if (result.songCount > 0) {
                totalDuration += result.padding;
            }
            result.songCount++;

        } catch (const std::exception& e) {
            songResult.errorMessage = std::string("Error: ") + e.what();
        }

        result.songs.push_back(songResult);
    }

    result.totalDuration = totalDuration;
    return result;
}

} // namespace services
} // namespace showtimecalc
