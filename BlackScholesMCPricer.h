#pragma once

#include <cmath>
#include <math.h>
#include <vector>

#include "Option.h"

// Pricer Monte-Carlo dans le modele de Black-Scholes (partie III)
class BlackScholesMCPricer {
public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    long long getNbPaths() const;
    void generate(int nb_paths);
    double operator()() const;
    std::vector<double> confidenceInterval() const;

private:
    Option* _option;
    double _initial_price;             // S0
    std::vector<double> _drifts;       // (r - sigma^2/2) (t_k - t_{k-1}), pour chaque pas k
    std::vector<double> _diffusions;   // sigma sqrt(t_k - t_{k-1}), pour chaque pas k
    double _discount;                  // facteur d'actualisation e^{-rT}
    long long _nbPaths;                // nombre de trajectoires simulées
    double _mean;                      // moyenne des payoffs actualisés = prix estimé
    double _sumSquaredDeviations;      // somme des carrés des écarts à la moyenne (Welford)
};
