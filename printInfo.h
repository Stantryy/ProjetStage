#ifndef PRINTINFO_H
#define PRINTINFO_H



#include "structures.h"

void printTest();
void printselectionEtat(bool courbeChange,int courbeSelect,int pointSelect);
void afficheValPoint(int courbeSelect, int pointSelect,vector<courbe> courbes);
void afficheLstPcCourbes(vector<courbe> courbes);

#endif