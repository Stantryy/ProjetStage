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

extern double nbPoints;
extern bool okTxt;
extern bool tracePCQ;
extern bool tracePCI;
extern bool tracerAvecPoint;
extern bool AffichePointDominant;
extern int pointSelec;
extern int courbeSelec;
extern int selectionAlgoPD;
struct PC {
    double x;
    double y;
    double w;
};

struct PH {
    double a, b, c, d;

    PH() : a(0), b(0), c(0), d(0) {}

    PH(double a_, double b_, double c_, double d_)
        : a(a_), b(b_), c(c_), d(d_) {}
};

struct Couleur {
    double r, g, b;

    Couleur() : r(0), g(0), b(0) {}

    Couleur(double r_, double g_, double b_)
        : r(r_), g(g_), b(b_) {}
};

struct courbe {
    std::vector<PC> points;
    Couleur couleur;

    courbe() = default;

    courbe(const std::vector<PC>& pts, const Couleur& c)
        : points(pts), couleur(c) {}
};

struct courbeC {
    std::vector<PointMassique> points;
    std::vector<Complexe> echantillons;
    std::vector<int> pointsDominants;
    Couleur couleur;
    bool isComplexe;
    Inversion inv;

    courbeC()
        : couleur(1.0, 0.0, 0.0),
          isComplexe(false) {}

    courbeC(bool complexe,
            const Couleur& c = Couleur(1.0, 0.0, 0.0))
        : couleur(c),
          isComplexe(complexe) {}

    courbeC(const std::vector<PointMassique>& pts,
            bool complexe,
            const Couleur& c = Couleur(1.0, 0.0, 0.0))
        : points(pts),
          couleur(c),
          isComplexe(complexe) {}
};
#endif