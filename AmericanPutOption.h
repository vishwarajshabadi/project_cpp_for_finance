#pragma once

#include "AmericanOption.h"

// Put américain (partie IV) : h(z) = K - z si K >= z, 0 sinon, exerçable à tout instant.
class AmericanPutOption : public AmericanOption {
public:
    AmericanPutOption(double expiry, double strike);
    double payoff(double z) const override;
};
