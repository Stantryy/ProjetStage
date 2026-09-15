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
    
    PH parametreHC;

    Couleur couleur;
    bool isComplexe;

    Inversion inv;

    Courbe()
        : couleur(1.0, 0.0, 0.0),
          isComplexe(false)
    {
    }

    Courbe(
        bool complexe,
        const Couleur& c = Couleur(1.0, 0.0, 0.0)
    )
        : couleur(c),
          isComplexe(complexe)
    {
    }

    Courbe(
        const std::vector<PointMassique>& pts,
        bool complexe,
        const Couleur& c = Couleur(1.0, 0.0, 0.0)
    )
        : points(pts),
          couleur(c),
          isComplexe(complexe)
    {
    }
};

#endif