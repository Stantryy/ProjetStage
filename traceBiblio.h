#ifndef TRACEBIBLIO_H
#define TRACEBIBLIO_H

#include "structures.h"
void tracePointsControle(int indiceCourbe,vector<courbe> courbes);
void traceBezier(int indiceCourbe,vector<courbe> courbes);
void traceBezierMassique(int indiceCourbe,vector<courbe> courbes);
void afficheT(float t, int indiceCourbe,vector<courbe> courbes);
void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size);
void traceBezierCPH(int indiceCourbe,vector<courbe> courbes,float alpha1,float b,float c,float d);
float h(float u, float a, float b, float c, float d);


#endif