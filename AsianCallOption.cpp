#include "AsianCallOption.h"

#include <stdexcept>

AsianCallOption::AsianCallOption(const std::vector<double>& timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike) {
    if (strike < 0.0)
        throw std::invalid_argument("AsianCallOption: strike must be non-negative");
}

double AsianCallOption::payoff(double z) const {
    return (z >= _strike) ? z - _strike : 0.0;
}
