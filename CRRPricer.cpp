#include "CRRPricer.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {

// Partie IV : pas de temps h = T / N du modele "limite de Black-Scholes"
double timeStep(const Option* option, int depth, double volatility) {
    if (option == nullptr) {
        throw std::invalid_argument("CRRPricer : option nulle");
    }
    if (depth < 1) {
        throw std::invalid_argument("CRRPricer : depth doit etre >= 1 avec les parametres de Black-Scholes");
    }
    if (volatility <= 0.0) {
        throw std::invalid_argument("CRRPricer : la volatilite doit etre > 0");
    }
    if (option->getExpiry() <= 0.0) {
        throw std::invalid_argument("CRRPricer : l'echeance doit etre > 0 avec les parametres de Black-Scholes");
    }
    return option->getExpiry() / depth;
}

// U = exp((r + sigma^2/2) h + sigma sqrt(h)) - 1
double blackScholesUp(const Option* option, int depth, double r, double sigma) {
    const double h = timeStep(option, depth, sigma);
    return std::exp((r + 0.5 * sigma * sigma) * h + sigma * std::sqrt(h)) - 1.0;
}

// D = exp((r + sigma^2/2) h - sigma sqrt(h)) - 1
double blackScholesDown(const Option* option, int depth, double r, double sigma) {
    const double h = timeStep(option, depth, sigma);
    return std::exp((r + 0.5 * sigma * sigma) * h - sigma * std::sqrt(h)) - 1.0;
}

// R = exp(r h) - 1
double blackScholesRate(const Option* option, int depth, double r, double sigma) {
    const double h = timeStep(option, depth, sigma);
    return std::exp(r * h) - 1.0;
}

}  // namespace

// Constructeur : enregistre les parametres du modele, puis verifie qu'ils sont valides
CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double up, double down, double interest_rate)
    : _option(option),
      _depth(depth),
      _asset_price(asset_price),
      _up(up),
      _down(down),
      _interest_rate(interest_rate),
      _tree(),
      _exercise(),
      _computed(false) {
    if (option == nullptr) {
        throw std::invalid_argument("CRRPricer : option nulle");
    }
    // Partie III : une option asiatique depend de tout le chemin, pas seulement du noeud
    if (option->isAsianOption()) {
        throw std::invalid_argument("CRRPricer : une option asiatique ne peut pas etre pricee dans un arbre recombinant");
    }
    if (depth < 0) {
        throw std::invalid_argument("CRRPricer : depth doit etre >= 0");
    }
    if (asset_price <= 0.0) {
        throw std::invalid_argument("CRRPricer : S0 doit etre > 0");
    }
    if (down <= -1.0) {
        throw std::invalid_argument("CRRPricer : il faut D > -1");
    }
    // Condition d'absence d'arbitrage : D < R < U
    if (!(down < interest_rate && interest_rate < up)) {
        throw std::invalid_argument("CRRPricer : arbitrage possible, il faut D < R < U");
    }

    _tree.setDepth(depth);
    // Partie IV : arbre de la politique d'exercice, pour une option americaine seulement
    if (option->isAmericanOption()) {
        _exercise.setDepth(depth);
    }
}

// Partie IV : constructeur delegue (approximation de Black-Scholes par arbre binomial)
CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double r, double volatility)
    : CRRPricer(option, depth, asset_price,
                blackScholesUp(option, depth, r, volatility),
                blackScholesDown(option, depth, r, volatility),
                blackScholesRate(option, depth, r, volatility)) {}

// Probabilite risque-neutre : q = (R - D) / (U - D)
double CRRPricer::riskNeutralProbability() const {
    return (_interest_rate - _down) / (_up - _down);
}

// Prix du sous-jacent au noeud (n, i) : S(n, i) = S0 (1+U)^i (1+D)^(n-i)
// i = nombre de hausses, n - i = nombre de baisses
double CRRPricer::stockPrice(int n, int i) const {
    return _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, n - i);
}

// Remplit l'arbre des prix de l'option H(n, i), de l'echeance vers la date 0
void CRRPricer::compute() {
    const double q = riskNeutralProbability();

    // Partie IV : option americaine. A l'echeance, H(N, i) = h(S(N, i)) et on exerce si
    // l'option rapporte strictement positif. Avant : H(n, i) = max(continuation, valeur
    // intrinseque), et on exerce quand la valeur intrinseque >= valeur de continuation.
    if (_option->isAmericanOption()) {
        for (int i = 0; i <= _depth; ++i) {
            const double payoff = _option->payoff(stockPrice(_depth, i));
            _tree.setNode(_depth, i, payoff);
            _exercise.setNode(_depth, i, payoff > 0.0);
        }
        for (int n = _depth - 1; n >= 0; --n) {
            for (int i = 0; i <= n; ++i) {
                const double continuation = (q * _tree.getNode(n + 1, i + 1)
                    + (1.0 - q) * _tree.getNode(n + 1, i)) / (1.0 + _interest_rate);
                const double intrinsic = _option->payoff(stockPrice(n, i));
                _exercise.setNode(n, i, intrinsic >= continuation);
                _tree.setNode(n, i, std::max(continuation, intrinsic));
            }
        }
        _computed = true;
        return;
    }

    // Option europeenne : a l'echeance N, H(N, i) = h(S(N, i))
    for (int i = 0; i <= _depth; ++i) {
        _tree.setNode(_depth, i, _option->payoff(stockPrice(_depth, i)));
    }

    // Recurrence arriere : H(n, i) = [q H(n+1, i+1) + (1-q) H(n+1, i)] / (1+R)
    for (int n = _depth - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            const double valeurHausse = _tree.getNode(n + 1, i + 1);
            const double valeurBaisse = _tree.getNode(n + 1, i);
            const double valeur = (q * valeurHausse + (1.0 - q) * valeurBaisse) / (1.0 + _interest_rate);
            _tree.setNode(n, i, valeur);
        }
    }

    _computed = true;
}

// Renvoie H(n, i), en calculant l'arbre s'il ne l'a pas encore ete
double CRRPricer::get(int n, int i) {
    if (!_computed) {
        compute();
    }
    return _tree.getNode(n, i);
}

// Partie IV : politique d'exercice, definie seulement pour une option americaine
bool CRRPricer::getExercise(int n, int i) {
    if (!_option->isAmericanOption()) {
        throw std::logic_error("CRRPricer::getExercise : definie seulement pour une option americaine");
    }
    if (!_computed) {
        compute();
    }
    return _exercise.getNode(n, i);
}

// Prix de l'option a la date 0
double CRRPricer::operator()(bool closed_form) {
    // Methode 1 : par l'arbre
    if (!closed_form) {
        if (!_computed) {
            compute();
        }
        return _tree.getNode(0, 0);
    }

    // Partie IV : la formule fermee suppose un exercice a l'echeance seulement
    if (_option->isAmericanOption()) {
        throw std::logic_error("CRRPricer : pas de formule fermee pour une option americaine");
    }

    // Methode 2 : formule fermee
    // H(0,0) = 1/(1+R)^N * somme_i C(N,i) q^i (1-q)^(N-i) h(S(N,i))
    // C(N,i) q^i (1-q)^(N-i) est calcule via les logarithmes (lgamma) pour eviter
    // le depassement de capacite de N! quand N est grand.
    const double q = riskNeutralProbability();
    const int N = _depth;
    double somme = 0.0;
    for (int i = 0; i <= N; ++i) {
        double logPoids = std::lgamma(N + 1.0) - std::lgamma(i + 1.0) - std::lgamma(N - i + 1.0);
        if (i > 0) {
            logPoids += i * std::log(q);
        }
        if (N - i > 0) {
            logPoids += (N - i) * std::log(1.0 - q);
        }
        somme += std::exp(logPoids) * _option->payoff(stockPrice(N, i));
    }
    return somme / std::pow(1.0 + _interest_rate, N);
}
