#pragma once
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

    void compute();                                   // procédure CRR (récurrence arrière)
    double get(int n, int i);                         // H(n, i)
    double operator()(bool closed_form = false);      // prix H(0, 0)
    bool getExercise(int n, int i);                   // Partie IV : politique d'exercice

private:
    Option* _option;
    int _depth;            // N
    double _asset_price;   // S0
    double _up;            // U
    double _down;          // D
    double _interest_rate; // R
    BinaryTree<double> _tree;   // stocke H(n, i)
    BinaryTree<bool> _exercise; // Partie IV : true si l'americaine doit etre exercee en (n, i)
    bool _computed;             // compute() a-t-il déjà été appelé ?

    double riskNeutralProbability() const;   // q = (R - D) / (U - D)
    double stockPrice(int n, int i) const;   // S(n, i) = S0 (1+U)^i (1+D)^(n-i)
};