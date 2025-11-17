#include "domain/Duration.h"
#include <sstream>
#include <iomanip>

namespace showtimecalc {
namespace domain {

Duration::Duration() : totalSeconds_(0.0) {}

Duration::Duration(double seconds) : totalSeconds_(seconds) {}

Duration::Duration(int hours, int minutes, int seconds)
    : totalSeconds_(hours * 3600.0 + minutes * 60.0 + seconds) {}

double Duration::getTotalSeconds() const {
    return totalSeconds_;
}

int Duration::getHours() const {
    return static_cast<int>(totalSeconds_) / 3600;
}

int Duration::getMinutes() const {
    return (static_cast<int>(totalSeconds_) % 3600) / 60;
}

int Duration::getSeconds() const {
    return static_cast<int>(totalSeconds_) % 60;
}

Duration Duration::operator+(const Duration& other) const {
    return Duration(totalSeconds_ + other.totalSeconds_);
}

Duration& Duration::operator+=(const Duration& other) {
    totalSeconds_ += other.totalSeconds_;
    return *this;
}

std::string Duration::toString() const {
    std::ostringstream oss;
    oss << getHours() << ":"
        << std::setfill('0') << std::setw(2) << getMinutes() << ":"
        << std::setfill('0') << std::setw(2) << getSeconds();
    return oss.str();
}

std::string Duration::toDetailedString() const {
    std::ostringstream oss;
    int h = getHours();
    int m = getMinutes();
    int s = getSeconds();

    if (h > 0) {
        oss << h << "h ";
    }
    if (m > 0 || h > 0) {
        oss << m << "m ";
    }
    oss << s << "s";

    return oss.str();
}

} // namespace domain
} // namespace showtimecalc
