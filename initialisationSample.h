#ifndef INITIALISATIONSAMPLE_H
#define INITIALISATIONSAMPLE_H
#include "structures.h"
#include "calculeCourbe.h"
#include "Courbe.h"
#include "inversion.h"
void ajouterCourbe(std::vector<PointMassique>& LstPoint, bool PComplexe,std::vector<Courbe>* courbesComplexe);

void initCourbe(int numCourbe,std::vector<Courbe>* courbesComplexe);
#endif