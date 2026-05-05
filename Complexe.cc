#include "Complexe.h"
#include <iostream>

// Constructeur
Complexe::Complexe(float x, float iy)
    : x(x), iy(iy) {}

void Complexe::afficher() const {
    std::cout << x
              << " + " 
              << iy<<"i"
              << std::endl;
}

void Complexe::setIY(float v) {
    iy = v;
}

float Complexe::getIY(){
    return iy;
}

void Complexe::setX(float v) {
    x = v;
}

float Complexe::getX(){
    return x;
}

Complexe Complexe::Somme(Complexe a,Complexe b){
    return Complexe(a.x+b.x,a.iy+b.iy);
}

Complexe Complexe::Multiplication(Complexe a,Complexe b){
    return Complexe(a.x*b.x-a.iy*b.iy,
                    a.x*b.iy+a.iy*b.x);
}

Complexe Complexe::Conjugee(Complexe a){
    return Complexe(a.x,-a.iy);
}

float Complexe::Module(Complexe a){
    return sqrt(a.x*a.x+a.iy*a.iy);
}

Complexe Complexe::Argument(Complexe a,Complexe b){
    return atan2(a.iy,a.x);
}
bool Complexe::isNull(Complexe a){
    if(a.iy<0){
        return true;
    }
    else{
        return false;
    }
}
