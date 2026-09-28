#ifndef COURBE_H
#define COURBE_H

#include <vector>
#include "structures.h"
#include "PointMassique.h"
#include "Complexe.h"
#include "Couleur.h"
#include "inversion.h"

class Courbe
{
public:

    std::vector<PointMassique> points;
    std::vector<Complexe> echantillons;
    std::vector<int> pointsDominants;

    // Paramètre homographique par défaut : identité (a=0, b=1, c=1, d=1)
    PH parametreHC = []{
        PH p;
        p.a = 0.0;
        p.b = 1.0;
        p.c = 1.0;
        p.d = 1.0;
        return p;
    }();

    Couleur couleur;
    bool isComplexe;

    Inversion inv;

    Courbe()
        : couleur(1.0, 0.0, 0.0),
          isComplexe(false)
    {
    }

    Courbe(bool complexe,
           const Couleur& c = Couleur(1.0, 0.0, 0.0))
        : couleur(c),
          isComplexe(complexe)
    {
    }

    Courbe(const std::vector<PointMassique>& pts,
           bool complexe,
           const Couleur& c = Couleur(1.0, 0.0, 0.0))
        : points(pts),
          couleur(c),
          isComplexe(complexe)
    {
    }
};

#endif