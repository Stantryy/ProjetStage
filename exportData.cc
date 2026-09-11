#include "exportData.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include <iostream>

using namespace std;

#include <fstream>

void exportLatexCourbe(courbeC courbe,string nom){ //tableu latex des courbes

        string nomF =
            "tableauLatex/courbesBezier" +
            nom +
            ".txt";

        ofstream fichier(nomF);

        if (!fichier.is_open())
        {
            cerr << "Erreur ouverture fichier : "
                 << nomF << endl;
            return;
        }

        // courbe actuelle
        const courbeC& C =courbe;

        fichier << "\\begin{table}[H]" << endl;
        fichier << "\\centering" << endl;
        fichier << "\\begin{tabular}{|c|c|c|c|c|}" << endl;
        fichier << "\\hline" << endl;
        fichier << "Point & $x$ & $y$ & $w_x$ & $w_y$ \\\\" << endl;
        fichier << "\\hline" << endl;

        for (int i = 0; i < C.points.size(); i++)
        {
            double x  = C.points[i].getCP().getX();
            double y  = C.points[i].getCP().getIY();
            double wx = C.points[i].getCW().getX();
            double wy = C.points[i].getCW().getIY();

            fichier << "$P_{" << i << "}$ & "
                    << x << " & "
                    << y << " & "
                    << wx << " & "
                    << wy
                    << " \\\\" << endl;
        }

        fichier << "\\hline" << endl;
        fichier << "\\end{tabular}" << endl;
        fichier << "\\caption{Sous-courbe "
                 << nom
                 << "}" << endl;
        fichier << "\\end{table}" << endl;

        fichier.close();
    
}

void exportPointDominant(courbeC courbe, string nom, double dt)
{

    //////////////////////////
    dt=1/dt;
    cout << "Nombre de PD : "
     << courbe.pointsDominants.size()
     << endl;

for (int id : courbe.pointsDominants)
{
    cout << "PD : " << id << endl;
}

    ////////////////////
    string nomF =
        "stockPointDominant/PointDominant" +
        nom +
        ".txt";

    ofstream fichier(nomF);

    if (!fichier.is_open())
    {
        cerr << "Erreur ouverture fichier : "
             << nomF << endl;
        return;
    }

    // Écriture en décimal avec 12 chiffres après la virgule
    fichier << fixed << setprecision(12);

    for (int id : courbe.pointsDominants){
        
    if (id < 0 || id >= (int)courbe.echantillons.size())
    {
        cerr << "Indice invalide : " << id << endl;
        continue;
    }

    double x = courbe.echantillons[id].getX();
    double y = courbe.echantillons[id].getIY();

    double vx = 0.0;
    double vy = 0.0;

    if (id > 0 && id < (int)courbe.echantillons.size() - 1)
    {
        vx =
            (courbe.echantillons[id + 1].getX()
            - courbe.echantillons[id - 1].getX())
            / (2.0 * dt);

        vy =
            (courbe.echantillons[id + 1].getIY()
            - courbe.echantillons[id - 1].getIY())
            / (2.0 * dt);
    }

    fichier << x << "/"
            << y << "#"
            << vx << "/"
            << vy
            << endl;
}

    fichier.close();
}