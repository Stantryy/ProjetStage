#ifndef COMPLEXE_H
#define COMPLEXE_H

class Complexe {
private:
    double x;
    double iy;

public:
    Complexe(double x = 0, double iy = 0);

    void afficher() const;

    void setX(double v);
    double getX() const;

    void setIY(double v);
    double getIY() const;

    Complexe Somme(Complexe b);
    Complexe Multiplication(const Complexe& b);
    Complexe Soustraction(const Complexe& b);
    Complexe Division(const Complexe& b);
    Complexe Conjugee();

    double Module();
    double Argument();

    bool isNull();
    bool isPoidComplexe() ;
};

#endif