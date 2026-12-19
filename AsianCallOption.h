#pragma once

#include <vector>

#include "AsianOption.h"

// Call asiatique arithmétique (partie III) : h = (moyenne - K) si moyenne >= K, 0 sinon.
class AsianCallOption : public AsianOption {
public:
    AsianCallOption(const std::vector<double>& timeSteps, double strike);
    double payoff(double z) const override;   // z = moyenne des prix observés

private:
    double _strike;   // K
};
