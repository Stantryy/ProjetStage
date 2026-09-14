#include "loadData.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

vector<DataPD> loadData(const string& nomFichier, vector<PointMassique> *LstPoint,vector<Courbe>* courbesComplexe)
{
    vector<DataPD> donnees;
    string cheminFichier = "stockPointDominant/" + nomFichier;
    ifstream fichier(cheminFichier);

    if (!fichier.is_open())
    {
        cerr << "Erreur ouverture fichier : "
             << nomFichier << endl;
        return donnees;
    }

    string ligne;

    while (getline(fichier, ligne))
    {
        if (ligne.empty())
            continue;

        DataPD data;

        // Séparation autour du #
        size_t positionDieze = ligne.find('#');

        if (positionDieze == string::npos)
        {
            cerr << "Ligne invalide : "
                 << ligne << endl;
            continue;
        }

        string partiePosition =
            ligne.substr(0, positionDieze);

        string partieTangente =
            ligne.substr(positionDieze + 1);

        // -------------------------
        // x / y
        // -------------------------

        stringstream ssPosition(partiePosition);

        string valeur;

        getline(ssPosition, valeur, '/');
        data.x = stod(valeur);

        getline(ssPosition, valeur, '/');
        data.y = stod(valeur);

        // -------------------------
        // vx / vy
        // -------------------------

        stringstream ssTangente(partieTangente);

        getline(ssTangente, valeur, '/');
        data.vx = stod(valeur);

        getline(ssTangente, valeur, '/');
        data.vy = stod(valeur);

        donnees.push_back(data);
    }

    fichier.close();
    
    for(int i=0;i<donnees.size()-1;i++){
        LstPoint->clear();
            cout << "Courbe R" << endl;
        LstPoint->push_back(PointMassique(
        Complexe(donnees[i].x,donnees[i].y),
        Complexe(1.0, 0.0)
        ));

        LstPoint->push_back(PointMassique(
            Complexe(donnees[i].x+donnees[i].vx,donnees[i].y+donnees[i].vy),
            Complexe(1.0, 0.0)
            ));

        LstPoint->push_back(PointMassique(
        Complexe(donnees[i+1].x,donnees[i+1].y),
        Complexe(1.0, 0.0)
        ));
        
        ajouterCourbe(*LstPoint, true, courbesComplexe);
    }
    

    cout << "Nombre de PD charges : "
         << donnees.size()
         << endl;

    return donnees;
}