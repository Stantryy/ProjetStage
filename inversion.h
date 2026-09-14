#ifndef INVERSION_H
#define INVERSION_H

#include "PointMassique.h"
#include "Complexe.h"

class Courbe;

struct Inversion {
    Complexe zOmega;
    double k;
};

Complexe xFonction(Complexe z);

Complexe calculerNouveauPoids(PointMassique P, Inversion inv);

Complexe calculerNouvellePosition(
    PointMassique P,
    Complexe varpi_j,
    Inversion inv
);

PointMassique inverserPoint(PointMassique P, Inversion inv);

Courbe inverserCourbe(const Courbe& courbe, Inversion inv);

#endif