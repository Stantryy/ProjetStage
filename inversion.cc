#include "inversion.h"
#include "structures.h"
#include "Courbe.h"


Complexe xFonction(Complexe z) {
    if (z.isNull()) {
        return Complexe(1.0, 0.0);
    }
    return z;
}
Complexe calculerNouveauPoids(PointMassique P, Inversion inv)
{
    Complexe zj = P.getCP();
    Complexe wj = P.getCW();

    // χ(ωj) × zj
    Complexe terme1 = xFonction(wj).Multiplication(zj);

    // ωj × zΩ
    Complexe terme2 = wj.Multiplication(inv.zOmega);

    // χ(ωj)×zj - ωj×zΩ
    Complexe diff = terme1.Soustraction(terme2);

    // conjugué
    return diff.Conjugee();
}
Complexe calculerNouvellePosition(PointMassique P, Complexe varpi_j, Inversion inv){
    Complexe wj = P.getCW();
    Complexe kC(sqrt(inv.k), 0.0);

    // zΩ × ϖj
    Complexe terme1 = inv.zOmega.Multiplication(varpi_j);

    // k × conjugué(ωj)
    Complexe terme2 = kC.Multiplication(wj.Conjugee());

    // numérateur
    Complexe numerateur = terme1.Somme(terme2);

    // dénominateur = χ(ϖj)
    Complexe denominateur = xFonction(varpi_j);

    return numerateur.Division(denominateur);
}

PointMassique inverserPoint(PointMassique P,Inversion inv){
    Complexe varpi_j =calculerNouveauPoids(P, inv);

    cout << endl;
    cout << "===== INV ====="
         << endl;

    cout << "P : ";
    P.afficher();

    Complexe Zj =calculerNouvellePosition(P,varpi_j,inv);


    return PointMassique(Zj,varpi_j);
}

Courbe inverserCourbe(const Courbe& courbe, Inversion inv)
{
    Courbe result;
    result.couleur = courbe.couleur;
    result.inv = courbe.inv;

    for (const auto& P : courbe.points) {
        result.points.push_back(inverserPoint(P, inv));
    }

    return result;
}