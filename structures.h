#ifndef STRUCTURES_H
#define STRUCTURES_H


#include "Complexe.h"

#include <GL/glut.h>
using namespace std;
#include <vector>
#include <iostream>
#include <math.h>


struct PC {
    float x;
    float y;
    float w;
};

struct PH {
    float a;
    float b,c,d;

};

struct courbe {
    std::vector<PC> points;
    PC couleur;
};

#endif