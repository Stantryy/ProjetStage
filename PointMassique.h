#ifndef POINTMASSIQUE_H
#define POINTMASSIQUE_H

#include "Complexe.h"

class PointMassique {
    private:
        Complexe cp;
        Complexe cw;
    
    public:
        PointMassique(Complexe cp = Complexe(0.0,0.0), Complexe cw = Complexe(0.0,0.0));
    
        void afficher() const;
    
        void setCP(Complexe v);
        Complexe getCP() const;
    
        void setCW(Complexe v);
        Complexe getCW() const;
    
        PointMassique SommeMassique(PointMassique b);
        PointMassique MultiplicationMassique(const Complexe a);

        bool poidComplexe();

    };
    
#endif
