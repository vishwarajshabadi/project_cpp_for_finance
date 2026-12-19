#pragma once

#include <vector>

class Option {
public:
    explicit Option(double expiry);
    virtual ~Option() = default;          // indispensable pour une classe de base polymorphe

    double getExpiry() const;

    // Fonction de payoff h(S), à définir dans les classes dérivées
    virtual double payoff(double S) const = 0;

    // Partie III : payoff d'une trajectoire h(S_t1, ..., S_tm). Version par defaut
    // (options europeennes) : seul le dernier prix compte, h(S_tm) = payoff(S_tm).
    virtual double payoffPath(const std::vector<double>& path) const;
    virtual bool isAsianOption() const;      // Partie III : false, sauf pour AsianOption

    // Partie IV
    virtual bool isAmericanOption() const;   // false, sauf pour AmericanOption

private:
    double _expiry;
};
