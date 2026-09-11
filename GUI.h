#ifndef GUI_H
#define GUI_H

#include "structures.h"
#include "loadData.h"

void drawGUI(
    int *mode,
    int *numCourbe,
    vector<PointMassique> *LstPoint,
    bool *PComplexe,
    int *degre,
    vector<double> *pX,
    vector<double> *pY,
    vector<double> *pWX,
    vector<double> *pWY,
    int *nbIter,
    bool *okTxt,
    bool *tracePCI,
    bool *tracePCQ,
    bool *tracerAvecPoint,
    bool *casteljauLineaire,
    double *dist,
    double *Scal,
    double *trX,
    double *trY,
    int *anglex,
    int *angley,
    int *courbeSelec,
    vector<courbeC> *courbesComplexe,
    int *nbCourbe,
    int *pointSelec,
    double *T,
    int *selectionAlgoPD,
    char *textePD
);

void cleanner(vector<courbeC> *courbesComplexe,int *nbCourbe);


#endif