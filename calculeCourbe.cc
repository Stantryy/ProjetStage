#include "calculeCourbe.h"
#include "structures.h"
#include "traceBiblio.h"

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


 /////////////////// pour subdivision régulière

// ─────────────────────────────────────────────────────────────────
// Calcule b pour h1 tel que W0 = W2 (ou ||Q0|| = ||Q2|| si vecteurs)
// h1(u) = bu / (c(1-u) + 2bu)
// avec a=0, d=2b
// Corollaire 1 : h1(0)=0, h1(1)=1/2
// ─────────────────────────────────────────────────────────────────
double calculerB_h1(courbeC P) {
    //Reel
    double w0 = P.points[0].getCW().getX();
    double w1 = P.points[1].getCW().getX();
    double w2 = P.points[2].getCW().getX();

    // Calcul de la somme massique S = P0 ⊕ 2⊙P1 ⊕ P2
    // poids

    double ws  = w0+2*w1+w2;

    // ── Cas 1 : w0 ≠ 0 et w2 ≠ 0 → deux points pondérés ──────────
    // On veut b² × ws = 1  (W0=W2=1 après normalisation)
    if (!(fabs(ws) < 1e-12)){
        return sqrt(1.0 / ws);
    }
    else{
        return 1.0;
    }
}

// ─────────────────────────────────────────────────────────────────
// Calcule a pour h2 — par symétrie a = b (démontré dans l'article)
// h2(u) = a(1-u)+u / (2a(1-u)+u)
// avec b=d=1, c=2a
// Corollaire 2 : h2(0)=1/2, h2(1)=1
// ─────────────────────────────────────────────────────────────────
double calculerA_h2(courbeC P) {
    // Symétrique de h1 → même calcul
    return calculerB_h1(P);
}

// ─────────────────────────────────────────────────────────────────
// Table 3 : sous-courbe Q via h1
// première sous courbe
// ─────────────────────────────────────────────────────────────────
courbeC sousCourbeH1(courbeC P) {
    vector<PointMassique> LstPM;
    double b;
    if(P.points.size()-1==2){
        b = calculerB_h1(P);
        Complexe bC(b, 0.0);
        Complexe b2 = bC.Multiplication(bC);
        Complexe deux(2.0, 0.0);
    
        LstPM.push_back ( P.points[0]);
    
        LstPM.push_back ( P.points[0]
            .SommeMassique(P.points[1])
            .MultiplicationMassique(bC));
    
            LstPM.push_back ( P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(deux))
            .SommeMassique(P.points[2])
            .MultiplicationMassique(b2));

    }


    // Construction des PH résultants pour affichage/debug
    // h1 : a=0, b=b, c=1, d=2b
    PH ph;
    ph.a = 0.0;
    ph.b = b;
    ph.c = 1.0;
    ph.d = 2.0 * b;
    cout<< endl;
    cout << "h1 → b=" << b
         << " | PH: a=" << ph.a
         << " b=" << ph.b
         << " c=" << ph.c
         << " d=" << ph.d << endl;

    courbeC result;
    result.couleur = P.couleur;
    for(int i=0;i<=P.points.size()-1;i++){
        result.points.push_back(LstPM[i]);
    }
    return result;
}

// ─────────────────────────────────────────────────────────────────
// Table 4 : sous-courbe R via h2
// Q0 = a² ⊙ (P0 ⊕ 2⊙P1 ⊕ P2)
// Q1 = a  ⊙ (P1 ⊕ P2)
// Q2 = P2
// ─────────────────────────────────────────────────────────────────
courbeC sousCourbeH2(courbeC P) {
    double a = calculerA_h2(P); //a = bh1
    Complexe aC(a, 0.0);
    Complexe a2 = aC.Multiplication(aC);
    Complexe deux(2.0, 0.0);

    PointMassique Q0 = P.points[0]
        .SommeMassique(P.points[1].MultiplicationMassique(deux))
        .SommeMassique(P.points[2])
        .MultiplicationMassique(a2);

    PointMassique Q1 = P.points[1]
        .SommeMassique(P.points[2])
        .MultiplicationMassique(aC);

    PointMassique Q2 = P.points[2];

    PH ph;
    ph.a = a;
    ph.b = 1.0; //pour aller au bout
    ph.c = 2.0 * a;
    ph.d = 1.0;

    cout << "h2 → a=" << a
         << " | PH: a=" << ph.a
         << " b=" << ph.b
         << " c=" << ph.c
         << " d=" << ph.d << endl;

    courbeC result;
    result.couleur = P.couleur;
    result.points  = {Q0, Q1, Q2};
    return result;
}

// Subdivision itérative : retourne toutes les sous-courbes après n itérations
vector<courbeC> subdiviserCourbe(courbeC courbeInit, int nbIterations) {
    vector<courbeC> courbes = {courbeInit}; //charge la courbe mère

    for (int iter = 0; iter < nbIterations; iter++) {
        vector<courbeC> nouvelles; //clear buffer courbe
        cout << "── Itération " << iter+1
             << " : " << courbes.size()
             << " courbe(s) → ";

        for (auto& c : courbes) { //itére sur la liste original ou sur les nouvelle si pas la première itération
            courbeC Q = sousCourbeH1(c);  // [0 ; 1/2] //sous courbe 1
            courbeC R = sousCourbeH2(c);  // [1/2 ; 1] //sous courbe 2

            if(iter==nbIterations-1){
                Couleur cool;
                cool.r=1.0,
                cool.g=0.0;
                cool.b=1.0;
                cout<<"Q controle :"<<endl;

                tracePointsC(Q,cool);
                for (int i = 0; i < Q.points.size(); i++) {
                    Q.points[i].afficher();
                }
                cool.r=0.0,
                cool.g=1.0;
                cool.b=0.0;
                tracePointsC(R,cool);
                cout<<"R controle :"<<endl;
                for (int i = 0; i < R.points.size(); i++) {
                    R.points[i].afficher();
                }
            }
    
            nouvelles.push_back(Q);
            nouvelles.push_back(R);
        }

        courbes = nouvelles; //charge les nouvelle courbe créer dans la  liste
        cout << courbes.size() << " courbes" << endl;
    }
    return courbes;
}


