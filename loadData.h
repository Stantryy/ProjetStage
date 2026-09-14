#ifndef LOADDATA_H
#define LOADDATA_H

#include <string>
#include <vector>
#include "structures.h"
#include "Courbe.h"
#include "initialisationSample.h"

struct DataPD
{
    double x;
    double y;

    double vx;
    double vy;
};

std::vector<DataPD> loadData(const std::string& nomFichier,vector<PointMassique> *LstPoint,vector<Courbe>* courbesComplexe);

#endif