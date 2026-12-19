#include "AmericanOption.h"

#include <stdexcept>

AmericanOption::AmericanOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {
    if (expiry < 0.0 || strike < 0.0)
        throw std::invalid_argument("AmericanOption: expiry and strike must be non-negative");
}

bool AmericanOption::isAmericanOption() const {
    return true;
}

double AmericanOption::getStrike() const {
    return _strike;
}
