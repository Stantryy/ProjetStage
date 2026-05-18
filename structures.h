#ifndef STRUCTURES_H
#define STRUCTURES_H


#include "Complexe.h"
#include "PointMassique.h"

#include <GL/glut.h>
using namespace std;
#include <vector>
#include <iostream>
#include <math.h>

extern bool okTxt;
struct PC {
    double x;
    double y;
    double w;
};

struct PH {
    double a;
    double b,c,d;

};

struct PHComplexe {
    Complexe a;
    Complexe b,c,d;

};

struct courbe {
    std::vector<PC> points;
    PC couleur;
};

struct courbeC {
    std::vector<PointMassique> points;
    PC couleur;
};

#endif