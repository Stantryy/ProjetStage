#ifndef INVERSION_H
#define INVERSION_H
#include "PointMassique.h"
struct courbeC;   // déclaration anticipée
#include "Complexe.h"
struct Inversion {
    Complexe zOmega;  // pôle Ω
    double k;          // rapport (réel non nul)
};

Complexe xFonction(Complexe z) ;
Complexe calculerNouveauPoids(PointMassique P, Inversion inv);
Complexe calculerNouvellePosition(PointMassique P, Complexe varpi_j, Inversion inv);
PointMassique inverserPoint(PointMassique P, Inversion inv);
courbeC inverserCourbe(courbeC courbe, Inversion inv);

#endif