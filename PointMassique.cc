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

void PointMassique::setCP(Complexe v) { cp = v; }
Complexe PointMassique::getCP() { return cp; }

void PointMassique::setCW(Complexe v) { cw = v; }
Complexe PointMassique::getCW() { return cw; }

PointMassique PointMassique::SommeMassique(PointMassique b){
    if (cw.isNull() && b.getCW().isNull()) { //si 2 vecteurs
        return PointMassique(
            cp.Somme(b.getCP()),
            Complexe(0.0,0.0)
        );
    }
    else if (cw.isNull() && !b.getCW().isNull()) {

        Complexe newCP(
            b.getCP().getX() + cp.getX() / b.getCW().getX(),
            b.getCP().getIY() + cp.getIY() / b.getCW().getX()
        );
    
        return PointMassique(newCP, b.getCW());
    }
    else if(!cw.isNull() && b.getCW().isNull()) {//si 1 vecteur et un point

    }
    else if(cw.Somme(b.getCW()).isNull()){ //si somme des poids est null

    }
    else if(!cw.Somme(b.getCW()).isNull()){ // si la somme des poids ne sont pas null

    }

    return PointMassique();
}

PointMassique PointMassique::MultiplicationMassique(const PointMassique& b){
    return PointMassique();
}