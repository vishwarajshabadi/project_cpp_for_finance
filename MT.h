#pragma once

#include <random>

// Générateur aléatoire unique du programme (partie III) : singleton qui encapsule
// un std::mt19937 (Mersenne Twister).
//  - Le constructeur est privé : seule la classe MT peut créer une instance.
//  - La copie est interdite : l'unique instance ne peut pas être dupliquée.
//  - L'instance est une variable statique locale de getInstance() (« singleton de Meyers ») :
//    créée au premier appel, initialisation garantie thread-safe depuis C++11.
// Toutes les simulations du programme tirent donc dans la même suite de nombres.
class MT {
public:
    static double rand_unif();   // réalisation de U([0, 1[)
    static double rand_norm();   // réalisation de N(0, 1)

private:
    MT();
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

    static MT& getInstance();

    std::mt19937 _generator;
    std::uniform_real_distribution<double> _uniform;
    std::normal_distribution<double> _normal;
};
