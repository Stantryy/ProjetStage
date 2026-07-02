#ifndef TRACEBIBLIO_H
#define TRACEBIBLIO_H

#include "structures.h"
void tracePointsControleComplexe(int indiceCourbe,courbeC& courbe, PH parametreHC);

void afficheT(double t, int indiceCourbe,courbeC& courbe);
void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size);
void traceBezierComplexe(int indiceCourbe, courbeC& courbe, PH parametreHC);
void traceBezierComplexe2(int indiceCourbe,courbeC& courbes,int nbIter);
void tracePointsC(courbeC& courbe,Couleur cool);

void traceBezierHomogaphiqueNnLineaire(int indice,courbeC& courbe,PH parametresHC);
void traceBezierHomogaphiqueLineaire(int indice,courbeC& courbe,int nbIter);
void traceAvecPoidComplexe(courbeC& courbes,int indice);
void traceCourbe(PointMassique p );

#endif