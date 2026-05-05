#ifndef COMPLEXE_H
#define COMPLEXE_H

#include <string>

class Complexe {
private:
    float x;
    float iy;

public:
    Complexe(float x ,float iy);

    void afficher() const;
    void setIY(float v);
    float getIY();
    void setX(float v);
    float getX();
    Complexe Complexe::Somme(Complexe a,Complexe b);

    
    Complexe Complexe::Multiplication(Complexe a,Complexe b);

    
    Complexe Complexe::Conjugee(Complexe a);

    
    float Complexe::Module(Complexe a);

    Complexe Complexe::Argument(Complexe a);

    bool Complexe::isNull(Complexe a);

};

#endif