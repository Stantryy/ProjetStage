#ifndef TRACEBIBLIO_H
#define TRACEBIBLIO_H
#include "Courbe.h"

#include "structures.h"
void tracePointsControleComplexe(int indiceCourbe,Courbe& courbe);

void afficheT(double t, int indiceCourbe,Courbe& courbe);
void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size);
void traceBezierComplexe(int indiceCourbe, Courbe& courbe);
void traceBezierComplexe2(int indiceCourbe,Courbe& courbe,int nbIter);
void tracePointsC(Courbe& courbe,Couleur cool);

void traceBezierHomogaphiqueNnLineaire(int indice,Courbe& courbe);
void traceBezierHomogaphiqueLineaire(int indice,Courbe& courbe,int nbIter);
void traceAvecPoidComplexe(Courbe& courbe,int indice);
void traceCourbe(PointMassique p );
void traceAvecPoidComplexePH(Courbe& courbe, int indice);

#endif