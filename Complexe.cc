#include "Complexe.h"
#include <iostream>
#include <cmath>

Complexe::Complexe(float x, float iy) : x(x), iy(iy) {}

void Complexe::afficher() const {
    std::cout << x;

    if (iy >= 0)
        std::cout << " + " << iy << "i";
    else
        std::cout << " - " << -iy << "i";

    std::cout << std::endl;
}

void Complexe::setIY(float v) { iy = v; }
float Complexe::getIY() { return iy; }

void Complexe::setX(float v) { x = v; }
float Complexe::getX() { return x; }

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

float Complexe::Module(){
    return sqrt(x*x + iy*iy);
}

float Complexe::Argument(){
    return atan2(iy, x);
}

// APRÈS (correct) : nul si le module est ~0
bool Complexe::isNull() {
    return (x*x + iy*iy) < 1e-9f;
}

Complexe Complexe::Soustraction(const Complexe& b){
    return Complexe(x - b.x, iy - b.iy);
}

Complexe Complexe::Division(const Complexe& b){
    float denom = b.x*b.x + b.iy*b.iy;

    return Complexe(
        (x*b.x + iy*b.iy)/denom,
        (iy*b.x - x*b.iy)/denom
    );
}