#include "Option.h"
#include <stdexcept>

Option::Option(double expiry) : _expiry(expiry) {
    if (expiry < 0.0)
        throw std::invalid_argument("Expiry must be non-negative");
}

double Option::getExpiry() const {
    return _expiry;
}

// Partie III : version par defaut (renvoie payoff dernier prix): options europeennes : h(S_tm)
double Option::payoffPath(const std::vector<double>& path) const {
    if (path.empty())
        throw std::invalid_argument("Option::payoffPath : trajectoire vide");
    return payoff(path.back());
}

// Partie III
bool Option::isAsianOption() const {
    return false;
}

// Partie IV
bool Option::isAmericanOption() const {
    return false;
}

