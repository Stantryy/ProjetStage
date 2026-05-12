#ifndef CALCULECOURBE_H
#define CALCULECOURBE_H
#include "structures.h"

PC bezier(float t, int indiceCourbe,vector<courbe> courbes);

PC bezierMassique(float t, int indiceCourbe,vector<courbe> courbes);
PC bezierCPH(float t, int indiceCourbe, vector<courbe> courbes);
float h(float u, float a, float b, float c, float d);
Complexe changementPHComplexe(float u, PHComplexe hc);
PointMassique bezierComplexe(Complexe t, int indiceCourbe, vector<courbeC> courbes);

PointMassique bezierComplexeReel(float t, int indiceCourbe, vector<courbeC> courbes);
PointMassique bezierComplexe(float t,courbeC courbeQ);
courbeC calculerQ(courbeC P,PHComplexe hc);
#endif