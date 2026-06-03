#include "PointMassique.h"
#include "structures.h"

PointMassique bezierComplexeDeg1(double t, courbeC courbe)
{
    auto& P = courbe.points;

    Complexe z0 = P[0].getCP();
    Complexe z1 = P[1].getCP();

    Complexe w0 = P[0].getCW();
    Complexe w1 = P[1].getCW();

    double mt = 1.0 - t;

    // numérateur
    Complexe N =
        w0.Multiplication(Complexe(mt,0))
        .Multiplication(z0)
        .Somme(
            w1.Multiplication(Complexe(t,0))
            .Multiplication(z1)
        );

    // dénominateur
    Complexe D =
        w0.Multiplication(Complexe(mt,0))
        .Somme(
            w1.Multiplication(Complexe(t,0))
        );

    // division complexe
    Complexe zt = N.Division(D);

    // poids final = 1
    return PointMassique(zt, Complexe(1,0));
}