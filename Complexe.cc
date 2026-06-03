#include "Complexe.h"
#include <iostream>
#include <cmath>

Complexe::Complexe(double x, double iy) : x(x), iy(iy) {}

void Complexe::afficher() const {
    std::cout << x;

    if (iy >= 0)
        std::cout << " + " << iy << "i";
    else
        std::cout << " - " << -iy << "i";

    std::cout << std::endl;
}

void Complexe::setIY(double v) { iy = v; }
double Complexe::getIY() const { return iy; }

void Complexe::setX(double v) { x = v; }
double Complexe::getX() const { return x; }

Complexe Complexe::Somme(Complexe b){
    return Complexe(x + b.x, iy + b.iy);
}

Complexe Complexe::Multiplication(const Complexe& b){
    return Complexe(
        x * b.x - iy * b.iy,
        x * b.iy + iy * b.x
    );
}

Complexe Complexe::Conjugee(){
    return Complexe(x, -iy);
}

double Complexe::Module(){
    return sqrt(x*x + iy*iy);
}

double Complexe::Argument(){
    return atan2(iy, x);
}

// APRÈS (correct) : nul si le module est ~0
bool Complexe::isNull() {
    return (x*x + iy*iy) < 1e-9f;
}

bool Complexe::isPoidComplexe() {
    return iy!=0;
}

Complexe Complexe::Soustraction(const Complexe& b){
    return Complexe(x - b.x, iy - b.iy);
}

Complexe Complexe::Division(const Complexe& b){
    double denom = b.x*b.x + b.iy*b.iy;

    return Complexe(
        (x*b.x + iy*b.iy)/denom,
        (iy*b.x - x*b.iy)/denom
    );
}