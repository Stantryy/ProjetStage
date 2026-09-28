#ifndef CALCULEAVECPOIDC_H
#define CALCULEAVECPOIDC_H
#include "Courbe.h"

PointMassique bezierComplexeAvecPH(double u, Courbe courbe);
PointMassique bezierComplexeDeg1(double t, Courbe courbe);
PointMassique bezierComplexeDeg2(double t, Courbe courbe);
PointMassique bezierComplexeDeg(double t, Courbe courbe);
void tracePoint(Courbe courbe,int indexC);
PointMassique bezierBernstein(double t, Courbe courbe);
PointMassique bezierComplexeDegN(double t, const Courbe& courbe);


#endif