#include "AsianOption.h"

#include <numeric>
#include <stdexcept>

namespace {

// Vérifie (t1, ..., tm) et renvoie tm, l'échéance de l'option.
// Appelée dans la liste d'initialisation, car la classe de base Option
// est construite avant le corps du constructeur.
double lastTimeStep(const std::vector<double>& timeSteps) {
    if (timeSteps.empty())
        throw std::invalid_argument("AsianOption: at least one time step is required");
    if (timeSteps.front() < 0.0)
        throw std::invalid_argument("AsianOption: time steps must be non-negative");
    for (std::size_t k = 1; k < timeSteps.size(); ++k)
        if (timeSteps[k] <= timeSteps[k - 1])
            throw std::invalid_argument("AsianOption: time steps must be strictly increasing");
    return timeSteps.back();
}

}  // namespace

AsianOption::AsianOption(const std::vector<double>& timeSteps)
    : Option(lastTimeStep(timeSteps)), _timeSteps(timeSteps) {}

const std::vector<double>& AsianOption::getTimeSteps() const {
    return _timeSteps;
}

double AsianOption::payoffPath(const std::vector<double>& path) const {
    if (path.empty())
        throw std::invalid_argument("AsianOption::payoffPath: empty path");
    const double average = std::accumulate(path.begin(), path.end(), 0.0)
                           / static_cast<double>(path.size());
    return payoff(average);   // payoff(double) est défini par AsianCallOption / AsianPutOption
}

bool AsianOption::isAsianOption() const {
    return true;
}
