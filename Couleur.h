#ifndef COULEUR_H
#define COULEUR_H

struct Couleur
{
    double r;
    double g;
    double b;

    Couleur(double r = 0.0, double g = 0.0, double b = 0.0)
        : r(r), g(g), b(b)
    {}
};

#endif