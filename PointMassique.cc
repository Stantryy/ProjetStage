#include "PointMassique.h"
#include <iostream>


PointMassique::PointMassique(Complexe cp, Complexe cw) : cp(cp), cw(cw) {}

void PointMassique::afficher() const {
    std::cout <<"Coordonées Complexe : " ;
    cp.afficher();
    std::cout<<" / Poids Massique : ";
    cw.afficher();
    std::cout<<" ."<<std::endl;

    
}
bool PointMassique::poidComplexe(){return cw.isPoidComplexe();}
void PointMassique::setCP(Complexe v) { cp = v; }
Complexe PointMassique::getCP() const { return cp; }

void PointMassique::setCW(Complexe v) { cw = v; }
Complexe PointMassique::getCW() const { return cw; }

PointMassique PointMassique::SommeMassique(PointMassique b)
{
    Complexe w1 = cw;
    Complexe w2 = b.getCW();

    Complexe denom = w1.Somme(w2);

    
    if (cw.isNull() && b.getCW().isNull()) { //2 vecteur
        return PointMassique(
            cp.Somme(b.getCP()),
            Complexe(0,0)
        );
    }
    else if (denom.isNull()) {
        Complexe vectNM = cp.Soustraction(b.getCP()); //l'erreur était ici avant : Complexe vectNM = b.getCP().Soustraction(cp);
        return PointMassique(
            w1.Multiplication(vectNM),
            Complexe(0,0)
        );
    }//////////////////////////////////////////////////////::
    else if (!cw.isNull() && b.getCW().isNull()) {
        Complexe translation = b.getCP().Division(cw); // (1/w)*u 
    
        return PointMassique(
            cp.Somme(translation), //point+translation
            cw
        );
    }
    else if (cw.isNull() && !b.getCW().isNull()) {
        Complexe translation = cp.Division(b.getCW()); 
    
        return PointMassique(
            b.getCP().Somme(translation),
            b.getCW()
        );
    }
    else {
        Complexe numer = w1.Multiplication(cp).Somme(w2.Multiplication(b.getCP()));

        Complexe barycentre = numer.Division(denom);

        return PointMassique(barycentre, denom);
    }
}

PointMassique PointMassique::MultiplicationMassique(Complexe a)
{
    Complexe produit = cw.Multiplication(a);

    // cas 1 : aw != 0
    if (!produit.isNull()) {
        return PointMassique(cp, produit);
    }

    // cas 2 : w != 0 et a = 0
    else if (!cw.isNull() && a.isNull()) {
        return PointMassique(
            Complexe(0,0),
            Complexe(0,0)
        );
    }

    // cas 3 : w = 0
    else if (cw.isNull()) {
        return PointMassique(
            cp.Multiplication(a),
            Complexe(0,0)
        );
    }

    return PointMassique();
}