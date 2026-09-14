#ifndef CORNIC_H
#define CORNIC_H
#include "structures.h"
#include "Courbe.h"

void calculPointsDominantsCornic(Courbe& courbe, int k, double seuilCos,int indice,char *textePD);
void affichePointsDominants(Courbe& courbe);


#endif