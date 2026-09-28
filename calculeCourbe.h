#ifndef CALCULECOURBE_H
#define CALCULECOURBE_H
#include "structures.h"
#include "Courbe.h"

double changementPH(double u, PH hc);

PointMassique bezierComplexe(double t, int indiceCourbe, Courbe courbes);
PointMassique bezierComplexe(double t, Courbe courbeQ);
Courbe calculerQ(Courbe P,PH hc);

double calculerB_h1(Courbe P);
double calculerA_h2(Courbe P);
Courbe sousCourbeH1(Courbe P);
Courbe sousCourbeH2(Courbe P);

vector<Courbe> subdiviserCourbe(Courbe courbeInit, int nbIterations);

vector<PointMassique> demiCercleDeg2(vector<PointMassique> LstPoint);

PointMassique bezierBernstein(double t, Courbe courbe);

#endif