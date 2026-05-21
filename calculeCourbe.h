#ifndef CALCULECOURBE_H
#define CALCULECOURBE_H
#include "structures.h"

double changementPH(double u, PH hc);

PointMassique bezierComplexe(double t, int indiceCourbe, vector<courbeC> courbes);
PointMassique bezierComplexe(double t,courbeC courbeQ);
courbeC calculerQ(courbeC P,PH hc);

courbeC calculerQh1(courbeC P, double b);
courbeC calculerRh2(courbeC P, double a);
double calculerB(courbeC P);
vector<courbeC> subdiviserCourbe(courbeC courbeInit, int nbIterations);
#endif