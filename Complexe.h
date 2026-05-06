#ifndef COMPLEXE_H
#define COMPLEXE_H

class Complexe {
private:
    float x;
    float iy;

public:
    Complexe(float x = 0, float iy = 0);

    void afficher() const;

    void setX(float v);
    float getX();

    void setIY(float v);
    float getIY();

    Complexe Somme(Complexe b);
    Complexe Multiplication(const Complexe& b);
    Complexe Soustraction(const Complexe& b);
    Complexe Division(const Complexe& b);
    Complexe Conjugee();

    float Module();
    float Argument();

    bool isNull();
};

#endif