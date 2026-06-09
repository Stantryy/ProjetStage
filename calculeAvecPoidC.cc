#include "PointMassique.h"
#include "structures.h"
#include "printInfo.h"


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

PointMassique bezierComplexeDeg2(double t, courbeC courbe)
{
    auto& P = courbe.points;
    Complexe z0 = P[0].getCP();
    Complexe z1 = P[1].getCP();
    Complexe z2 = P[2].getCP();
    Complexe w0 = P[0].getCW();
    Complexe w1 = P[1].getCW();
    Complexe w2 = P[2].getCW();



    double mt = 1.0 - t;
    Complexe B0(mt*mt, 0);
    Complexe B1(2*t*mt, 0);
    Complexe B2(t*t, 0);

    // Dénominateur
    Complexe D = w0.Multiplication(B0)
                 .Somme(w1.Multiplication(B1))
                 .Somme(w2.Multiplication(B2));
    Complexe N = w0.Multiplication(B0).Multiplication(z0)
                 .Somme(w1.Multiplication(B1).Multiplication(z1))
                 .Somme(w2.Multiplication(B2).Multiplication(z2));

    // Si D est nul, on retourne un vecteur
    if (D.isNull()) {

        return PointMassique(N, Complexe(0,0));
    }

    Complexe zt = N.Division(D);
    return PointMassique(zt, Complexe(1,0));
}

PointMassique bezierComplexeDeg(double t, courbeC courbe)
{
    if(courbe.points.size()==2){
        return bezierComplexeDeg1(t, courbe);
    }
    else{
        return bezierComplexeDeg2(t, courbe);
    }
}