#pragma once

#include <cmath>
#include <math.h>

#include "Option.h"
#include "BinaryTree.h"

class CRRPricer {
public:
    CRRPricer(Option* option, int depth, double asset_price,
              double up, double down, double interest_rate);

    // Partie IV : modele "limite de Black-Scholes". Avec h = T / N :
    //   U = exp((r + sigma^2/2) h + sigma sqrt(h)) - 1
    //   D = exp((r + sigma^2/2) h - sigma sqrt(h)) - 1
    //   R = exp(r h) - 1
    CRRPricer(Option* option, int depth, double asset_price,
              double r, double volatility);

    // Remplit l'arbre des valeurs de l'option H(n, i) (et la politique d'exercice si americaine)
    void compute();

    // Renvoie H(n, i), la valeur de l'option au noeud (n, i)
    double get(int n, int i);

    // Prix de l'option a la date 0 (arbre par defaut, ou formule fermee si closed_form = true)
    double operator()(bool closed_form = false);

    // Partie IV : politique d'exercice pour une option americaine au noeud (n, i)
    bool getExercise(int n, int i);

private:
    // Outils de calcul internes
    double riskNeutralProbability() const;   // q = (R - D) / (U - D)
    double stockPrice(int n, int i) const;   // S(n, i) = S0 (1+U)^i (1+D)^(n-i)

    // Attributs (declares dans le meme ordre que la liste d'initialisation)
    Option* _option;
    int _depth;
    double _asset_price;
    double _up;
    double _down;
    double _interest_rate;
    BinaryTree<double> _tree;     // _tree[n][i] = H(n, i)
    BinaryTree<bool> _exercise;   // Partie IV : true si l'americaine doit etre exercee en (n, i)
    bool _computed;               // vrai une fois l'arbre calcule
};
