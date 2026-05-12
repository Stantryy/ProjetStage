#ifndef CALCULECOURBE_H
#define CALCULECOURBE_H
#include "structures.h"

PC bezier(float t, int indiceCourbe,vector<courbe> courbes);

PC bezierMassique(float t, int indiceCourbe,vector<courbe> courbes);
PC bezierCPH(float t, int indiceCourbe, vector<courbe> courbes);
float h(float u, float a, float b, float c, float d);
float changementPHComplexe(float u, PH hc);

PointMassique bezierComplexe(float t, int indiceCourbe, vector<courbeC> courbes);
PointMassique bezierComplexe(float t,courbeC courbeQ);
courbeC calculerQ(courbeC P,PH hc);
#endif