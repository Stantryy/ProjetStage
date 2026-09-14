#ifndef EXPORTDATA_H
#define EXPORTDATA_H
#include "Courbe.h"

#include "structures.h"
#include <string>
#include <iomanip>
void exportLatexCourbe(Courbe courbes,string nom);
void exportPointDominant(Courbe courbe, string nom, double dt);

#endif