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

void exportPointDominant(courbeC courbe, string nom)
{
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


    for (int id : courbe.pointsDominants)
{
    const PointMassique& p = courbe.points[id];

    double x  = p.getCP().getX();
    double y  = p.getCP().getIY();
    double wx = p.getCW().getX();
    double wy = p.getCW().getIY();

    fichier << id << "/" 
            << x << "/" 
            << y << "/" 
            << wx << "/" 
            << wy << endl;
}

    fichier.close();
}