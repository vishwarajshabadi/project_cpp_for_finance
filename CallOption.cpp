#include "CallOption.h"

#include <algorithm>

// Constructeur : transmet l'echeance et le strike au constructeur de EuropeanVanillaOption,
// qui verifie qu'ils sont positifs ou nuls
CallOption::CallOption(double expiry, double strike)
    : EuropeanVanillaOption(expiry, strike) {}

// Payoff d'un call : h(z) = max(z - K, 0)
// z est le prix du sous-jacent a l'echeance
double CallOption::payoff(double z) const {
    return std::max(z - getStrike(), 0.0);
}

// Indique qu'il s'agit d'un call
optionType CallOption::GetOptionType() const {
    return optionType::call;
}
