#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "inversion.h"
#include "Complexe.h"
#include "PointMassique.h"

#include <GL/glut.h>
using namespace std;
#include <vector>
#include <iostream>
#include <math.h>


void ajoutCourbe();
void actualiseCourbe();
void compileCourbe();
void initParamH(int mode);

extern bool okTxt;
extern bool tracePCQ;
extern bool tracePCI;
extern bool tracerAvecPoint;
extern int pointSelec;
extern int courbeSelec;
struct PC {
    double x;
    double y;
    double w;
};

struct PH {
    double a;
    double b,c,d;

};

struct Couleur {
    double r,g,b;
};

struct courbe {
    std::vector<PC> points;
    PC couleur;
};

struct courbeC {
    std::vector<PointMassique> points;
    Couleur couleur;
    bool isComplexe;
    Inversion inv;

};

#endif