#pragma once

#include <vector>

#include "AsianOption.h"

// Put asiatique arithmétique (partie III) : h = (K - moyenne) si K >= moyenne, 0 sinon.
class AsianPutOption : public AsianOption {
public:
    AsianPutOption(const std::vector<double>& timeSteps, double strike);
    double payoff(double z) const override;   // z = moyenne des prix observés

private:
    double _strike;   // K
};
