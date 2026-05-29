#ifndef CALCULECOURBE_H
#define CALCULECOURBE_H
#include "structures.h"

double changementPH(double u, PH hc);

PointMassique bezierComplexe(double t, int indiceCourbe, vector<courbeC> courbes);
PointMassique bezierComplexe(double t,courbeC courbeQ);
courbeC calculerQ(courbeC P,PH hc);

double calculerB_h1(courbeC P);
double calculerA_h2(courbeC P);
courbeC sousCourbeH1(courbeC P);
courbeC sousCourbeH2(courbeC P);

vector<courbeC> subdiviserCourbe(courbeC courbeInit, int nbIterations);

vector<PointMassique> demiCercleDeg2(vector<PointMassique> LstPoint);
#endif