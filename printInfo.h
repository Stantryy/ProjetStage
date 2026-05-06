#ifndef PRINTINFO_H
#define PRINTINFO_H



#include "structures.h"

void printTest();
void printTestSommePM();
void printTestMultiplicationPM();
void printselectionEtat(bool courbeChange,int courbeSelect,int pointSelect);
void afficheValPoint(int courbeSelect, int pointSelect,vector<courbe> courbes);
void afficheLstPcCourbes(vector<courbe> courbes);
void printMode(bool changeMode,int modeselect,float alpha1,float b,float c,float d);
#endif