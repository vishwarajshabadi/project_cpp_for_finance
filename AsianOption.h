#pragma once

#include <vector>

#include "Option.h"

// Option asiatique (partie III) : le payoff porte sur la moyenne arithmétique des prix
// du sous-jacent aux dates d'observation t1 < t2 < ... < tm. L'échéance est T = tm.
//constructeur verifie dates bon ordre et positive
class AsianOption : public Option {
public:
    explicit AsianOption(const std::vector<double>& timeSteps);   // (t1, ..., tm)

    const std::vector<double>& getTimeSteps() const;

    // h(S_t1, ..., S_tm) = payoff((S_t1 + ... + S_tm) / m)
    // final interdit aux classes derivees de redefinir payoffPath
    double payoffPath(const std::vector<double>& path) const override final;

    bool isAsianOption() const override;

private:
    std::vector<double> _timeSteps;   // (t1, ..., tm)
};
