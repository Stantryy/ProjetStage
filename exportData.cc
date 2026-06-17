#include "exportData.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include <iostream>

using namespace std;

#include <fstream>

void exportLatexCourbe(vector<courbeC> courbes){ //tableu latex des courbes
    for(int j = 0; j < courbes.size(); j++)
    {
        string nomF =
            "tableauLatex/courbesBezier" +
            to_string(j) +
            ".txt";

        ofstream fichier(nomF);

        if (!fichier.is_open())
        {
            cerr << "Erreur ouverture fichier : "
                 << nomF << endl;
            continue;
        }

        // courbe actuelle
        const courbeC& C = courbes[j];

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
                 << j
                 << "}" << endl;
        fichier << "\\end{table}" << endl;

        fichier.close();
    }
}