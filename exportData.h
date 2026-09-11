#ifndef EXPORTDATA_H
#define EXPORTDATA_H

#include "structures.h"
#include <string>
#include <iomanip>
void exportLatexCourbe(courbeC courbes,string nom);
void exportPointDominant(courbeC courbe, string nom, double dt);

#endif