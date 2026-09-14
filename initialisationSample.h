#ifndef INITIALISATIONSAMPLE_H
#define INITIALISATIONSAMPLE_H
#include "structures.h"
#include "calculeCourbe.h"
#include "Courbe.h"

void initCourbe(int numCourbe,
    vector<PointMassique> *LstPoint,bool *PComplexe,int *degre,vector<double> *pX,vector<double> *pY,vector<double> *pWX,vector<double> *pWY);
#endif