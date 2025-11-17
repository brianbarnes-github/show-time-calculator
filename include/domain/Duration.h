#pragma once

#include <string>

namespace showtimecalc {
namespace domain {

class Duration {
public:
    Duration();
    explicit Duration(double seconds);
    Duration(int hours, int minutes, int seconds);

    double getTotalSeconds() const;
    int getHours() const;
    int getMinutes() const;
    int getSeconds() const;

    Duration operator+(const Duration& other) const;
    Duration& operator+=(const Duration& other);

    std::string toString() const;
    std::string toDetailedString() const;

private:
    double totalSeconds_;
};

} // namespace domain
} // namespace showtimecalc
