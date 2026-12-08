#pragma once

#include "AmericanOption.h"

// Call américain (partie IV) : h(z) = z - K si z >= K, 0 sinon, exerçable à tout instant.
class AmericanCallOption : public AmericanOption {
public:
    AmericanCallOption(double expiry, double strike);
    double payoff(double z) const override;
};
