#include "calculeCourbe.h"
#include "structures.h"

PointMassique bezierComplexe(double t, int indiceCourbe, vector<courbeC> courbes)
{
    vector<PointMassique> P = courbes[indiceCourbe].points;

    Complexe tC(t,0);
    Complexe mt(1-t,0);

    PointMassique A =
        P[0].MultiplicationMassique(mt)
        .SommeMassique(
            P[1].MultiplicationMassique(tC)
        );

    PointMassique B =
        P[1].MultiplicationMassique(mt)
        .SommeMassique(
            P[2].MultiplicationMassique(tC)
        );

    return
        A.MultiplicationMassique(mt)
        .SommeMassique(
            B.MultiplicationMassique(tC)
        );
}

PointMassique bezierComplexe(double t,courbeC courbeQ)
{
    vector<PointMassique> P = courbeQ.points;

    Complexe tC(t,0);
    Complexe mt(1-t,0);

    PointMassique A =
        P[0].MultiplicationMassique(mt)
        .SommeMassique(
            P[1].MultiplicationMassique(tC)
        );

    PointMassique B =
        P[1].MultiplicationMassique(mt)
        .SommeMassique(
            P[2].MultiplicationMassique(tC)
        );

    return
        A.MultiplicationMassique(mt)
        .SommeMassique(
            B.MultiplicationMassique(tC)
        );
}

double changementPH(double u, PH hc){ // calcule du changement de paramètre homographique
    
    double num = (hc.a*(1-u) + hc.b*u);
    double denom = hc.c*(1-u) + hc.d*u;

    if (fabs(denom) < 1e-6)
    return 0.0f;
    
    return  (num/ denom);

}

courbeC calculerQ(courbeC P, PH hc) {
    Complexe a = Complexe(hc.a,0.0), b = Complexe(hc.b,0.0),c = Complexe(hc.c,0.0),d = Complexe(hc.d,0.0);

    Complexe ca = c.Somme(a.Multiplication(Complexe(-1, 0)));  // c - a
    Complexe db = d.Somme(b.Multiplication(Complexe(-1, 0)));  // d - b

    Complexe deux(2, 0);

    // Q0 = (c-a)²⊙P₀ ⊕ 2a(c-a)⊙P₁ ⊕ a²⊙P₂
    PointMassique Q0 =
        P.points[0].MultiplicationMassique(ca.Multiplication(ca))
        .SommeMassique(P.points[1].MultiplicationMassique(deux.Multiplication(a).Multiplication(ca)))
        .SommeMassique(P.points[2].MultiplicationMassique(a.Multiplication(a)));

    // Q1 = (c-a)(d-b)⊙P₀ ⊕ (bc-2ab+ad)⊙P₁ ⊕ ab⊙P₂
    Complexe coefQ1 = b.Multiplication(c)
                      .Somme(deux.Multiplication(a).Multiplication(b).Multiplication(Complexe(-1,0)))
                      .Somme(a.Multiplication(d));
    PointMassique Q1 =
        P.points[0].MultiplicationMassique(ca.Multiplication(db))
        .SommeMassique(P.points[1].MultiplicationMassique(coefQ1))
        .SommeMassique(P.points[2].MultiplicationMassique(a.Multiplication(b)));

    // Q2 = (d-b)²⊙P₀ ⊕ 2b(d-b)⊙P₁ ⊕ b²⊙P₂
    PointMassique Q2 =
        P.points[0].MultiplicationMassique(db.Multiplication(db))
        .SommeMassique(P.points[1].MultiplicationMassique(deux.Multiplication(b).Multiplication(db)))
        .SommeMassique(P.points[2].MultiplicationMassique(b.Multiplication(b)));

    courbeC result;
    result.couleur = P.couleur;
    /*
    cout<<"Debut Q :"<<endl;
    Q0.afficher();
    Q1.afficher();
    Q2.afficher();
    cout<<"////////////////////////::: fin Q :"<<endl;*/

    result.points = {Q0, Q1, Q2};
    return result;
}
