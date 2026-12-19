#include "AmericanCallOption.h"

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry, strike) {}

double AmericanCallOption::payoff(double z) const {
    return (z >= getStrike()) ? z - getStrike() : 0.0;
}
