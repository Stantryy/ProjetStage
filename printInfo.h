#ifndef PRINTINFO_H
#define PRINTINFO_H



#include "structures.h"

void printTest();
void printTestSommePM();
void printTestMultiplicationPM();
void printselectionEtat(bool courbeChange,int courbeSelect,int pointSelect);
void afficheValPoint(int courbeSelect, int pointSelect,vector<courbe> courbes);
void afficheLstPcCourbes(vector<courbe> courbes);
void printMode(bool changeMode,int modeselect);
void printCalculCourbe();
void debugCourbeComplexe(const courbeC& courbe,double u,const PointMassique& p);

#endif