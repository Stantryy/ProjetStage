#ifndef TRACEBIBLIO_H
#define TRACEBIBLIO_H

#include "structures.h"
void tracePointsControleComplexe(int indiceCourbe,vector<courbeC> courbes, PH parametreHC);

void afficheT(double t, int indiceCourbe,vector<courbe> courbes);
void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size);
void traceBezierComplexe(int indiceCourbe,vector<courbeC> courbes,PH parametreHC);
void traceBezierComplexe2(int indiceCourbe,vector<courbeC> courbes,int nbIter);
void tracePointsC(courbeC courbe,Couleur cool);

void traceBezierHomogaphiqueLineaire(vector<courbeC> courbesComplexe,vector<PH> parametresHC);
void traceBezierHomogaphiqueNnLineaire(vector<courbeC> courbesComplexe, int nbIter);
void traceBezierHomogaphiqueNnLineaireDeg3(vector<courbeC> courbesComplexe, int nbIter);
#endif