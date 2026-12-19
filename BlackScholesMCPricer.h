#pragma once

// <cmath> et <math.h> : comme dans les autres pricers, un main de notation qui appelle exp()
// ou sqrt() sans inclure <cmath> compile quand même (tests/test1.cpp le fait).
// <cmath> déclare std::exp ; <math.h> garantit aussi ::exp, utilisé sans std::.
#include <cmath>
#include <math.h>
#include <vector>

#include "Option.h"

// Pricer Monte-Carlo dans le modèle de Black-Scholes (partie III).
// Le prix H0 = e^{-rT} E[h(S_t1, ..., S_tm)] est estimé par la moyenne des payoffs
// actualisés de trajectoires simulées. Chaque appel à generate() met à jour la moyenne
// et la variance sans stocker aucune trajectoire (algorithme de Welford).
class BlackScholesMCPricer {
public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    long long getNbPaths() const;                     // trajectoires simulées depuis le début
    void generate(int nb_paths);                      // simule nb_paths trajectoires de plus
    double operator()() const;                        // estimation courante du prix
    std::vector<double> confidenceInterval() const;   // IC à 95 % : {borne inf, borne sup},
                                                      // ]-inf, +inf[ sous 100 trajectoires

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
