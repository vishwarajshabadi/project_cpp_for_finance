#include "BlackScholesMCPricer.h"

#include <limits>
#include <stdexcept>

#include "AsianOption.h"
#include "MT.h"

namespace {

// Nombre de trajectoires à partir duquel l'intervalle de confiance du TCL est utilisé.
constexpr long long minPathsForInterval = 100;

}  // namespace

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
                                           double interest_rate, double volatility)
    : _option(option), _initial_price(initial_price), _discount(1.0),
      _nbPaths(0), _mean(0.0), _sumSquaredDeviations(0.0) {
    if (option == nullptr)
        throw std::invalid_argument("BlackScholesMCPricer: null option");
    if (option->isAmericanOption())
        throw std::invalid_argument("BlackScholesMCPricer: American options cannot be priced by this Monte Carlo method");
    if (initial_price <= 0.0)
        throw std::invalid_argument("BlackScholesMCPricer: initial price must be positive");
    if (volatility < 0.0)
        throw std::invalid_argument("BlackScholesMCPricer: volatility must be non-negative");

    // Dates de la trajectoire : (t1, ..., tm) pour une asiatique, (T) sinon (m = 1).
    std::vector<double> times;
    if (option->isAsianOption()) {
        const AsianOption* asian = dynamic_cast<const AsianOption*>(option);
        if (asian == nullptr)
            throw std::invalid_argument("BlackScholesMCPricer: an Asian option must derive from AsianOption");
        times = asian->getTimeSteps();
    } else {
        times.push_back(option->getExpiry());
    }

    // Coefficients de chaque pas, calculés une seule fois :
    // S_tk = S_t(k-1) * exp((r - sigma^2/2)(t_k - t_(k-1)) + sigma sqrt(t_k - t_(k-1)) Z_k)
    double previous = 0.0;
    for (double t : times) {
        const double dt = t - previous;
        _drifts.push_back((interest_rate - 0.5 * volatility * volatility) * dt);
        _diffusions.push_back(volatility * std::sqrt(dt));
        previous = t;
    }
    _discount = std::exp(-interest_rate * option->getExpiry());
}

long long BlackScholesMCPricer::getNbPaths() const {
    return _nbPaths;
}

void BlackScholesMCPricer::generate(int nb_paths) {
    if (nb_paths < 0)
        throw std::invalid_argument("BlackScholesMCPricer::generate: nb_paths must be non-negative");

    const std::size_t m = _drifts.size();
    std::vector<double> path(m);   // trajectoire courante : variable locale, jamais stockée dans l'objet

    for (int p = 0; p < nb_paths; ++p) {
        // Trajectoire de Black-Scholes (S_t1, ..., S_tm), avec Z_k ~ N(0, 1) tiré par MT
        double s = _initial_price;
        for (std::size_t k = 0; k < m; ++k) {
            s *= std::exp(_drifts[k] + _diffusions[k] * MT::rand_norm());
            path[k] = s;
        }
        const double x = _discount * _option->payoffPath(path);   // payoff actualisé

        // Mise à jour en ligne (Welford) de la moyenne et de la somme des carrés des écarts :
        //   moyenne_n = moyenne_(n-1) + (x - moyenne_(n-1)) / n
        ++_nbPaths;
        const double delta = x - _mean;
        _mean += delta / static_cast<double>(_nbPaths);
        _sumSquaredDeviations += delta * (x - _mean);
    }
}

double BlackScholesMCPricer::operator()() const {
    if (_nbPaths == 0)
        throw std::logic_error("BlackScholesMCPricer: price undefined, call generate() first");
    return _mean;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const {
    if (_nbPaths == 0)
        throw std::logic_error("BlackScholesMCPricer: confidence interval undefined, call generate() first");

    // L'IC à 95 % vient du théorème central limite, qui ne vaut que pour un grand nombre de
    // trajectoires. Avec peu de trajectoires, l'écart-type empirique ne mesure pas l'erreur :
    // si les 10 premiers payoffs sont tous égaux (tous nuls pour un call, tous égaux à 1 pour
    // une digitale), il est nul, l'IC a une largeur nulle et une boucle « generate(10) jusqu'à
    // IC < 0.01 » (test2.cpp) s'arrête à 10 trajectoires sur un prix faux (environ une
    // exécution de test2 sur 16). En dessous du seuil, la précision est inconnue : l'IC renvoyé
    // est ]-inf, +inf[. Avec 100 trajectoires, ce risque tombe à environ 5e-16 par option.
    if (_nbPaths < minPathsForInterval) {
        const double infinity = std::numeric_limits<double>::infinity();
        return {-infinity, infinity};
    }
    const double n = static_cast<double>(_nbPaths);
    const double variance = _sumSquaredDeviations / (n - 1.0);   // variance empirique sans biais
    const double halfWidth = 1.96 * std::sqrt(variance / n);     // 1.96 = quantile à 97,5 % de N(0, 1)
    return {_mean - halfWidth, _mean + halfWidth};
}
