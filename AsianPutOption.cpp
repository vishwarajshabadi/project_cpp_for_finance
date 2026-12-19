#include "AsianPutOption.h"

#include <stdexcept>

AsianPutOption::AsianPutOption(const std::vector<double>& timeSteps, double strike)
    : AsianOption(timeSteps), _strike(strike) {
    if (strike < 0.0)
        throw std::invalid_argument("AsianPutOption: strike must be non-negative");
}

double AsianPutOption::payoff(double z) const {
    return (z <= _strike) ? _strike - z : 0.0;
}
