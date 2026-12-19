#pragma once

#include <random>

// Singleton encapsulant un generateur std::mt19937 unique pour tout le programme
class MT {
public:
    static double rand_unif();   // U([0, 1[)
    static double rand_norm();   // N(0, 1)

private:
    MT();
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;

    static MT& getInstance();

    std::mt19937 _generator;
    std::uniform_real_distribution<double> _uniform;
    std::normal_distribution<double> _normal;
};
