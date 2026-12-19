#pragma once

#include "Option.h"

// Option américaine (partie IV) : son détenteur peut l'exercer à tout instant jusqu'à
// l'échéance T incluse. Classe abstraite définie par T et K ; le payoff (call ou put)
// est donné par les classes dérivées.
class AmericanOption : public Option {
public:
    AmericanOption(double expiry, double strike);   // T >= 0 et K >= 0

    bool isAmericanOption() const override;

protected:
    double getStrike() const;   // réservé aux classes dérivées (calcul du payoff)

private:
    double _strike;   // K
};
