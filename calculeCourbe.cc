#include "calculeCourbe.h"
#include "structures.h"
#include "traceBiblio.h"
#include "exportData.h"


PointMassique bezierComplexe(double t, int indiceCourbe, courbeC courbe){
    vector<PointMassique> P = courbe.points;
    //de casteljau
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

PointMassique bezierComplexe(double t,courbeC courbeQ){
    vector<PointMassique> P = courbeQ.points;
    //de casteljau
    vector<PointMassique> PABC;
    Complexe tC(t,0);
    Complexe mt(1-t,0);

    PABC.push_back(
        P[0].MultiplicationMassique(mt)
        .SommeMassique(
            P[1].MultiplicationMassique(tC)
        ));

    PABC.push_back(
        P[1].MultiplicationMassique(mt)
        .SommeMassique(
            P[2].MultiplicationMassique(tC)
        ));

    if(P.size()==3){
        return PABC[0].MultiplicationMassique(mt)
        .SommeMassique(
            PABC[1].MultiplicationMassique(tC));
    }
    else if(P.size()==4){
        PABC.push_back(
            P[2].MultiplicationMassique(mt)
            .SommeMassique(
                P[3].MultiplicationMassique(tC)
            ));
        PABC.push_back(PABC[0].MultiplicationMassique(mt)
        .SommeMassique(
            PABC[1].MultiplicationMassique(tC)
        ));

        PABC.push_back(PABC[1].MultiplicationMassique(mt)
        .SommeMassique(
            PABC[2].MultiplicationMassique(tC)
        ));

        return PABC[3].MultiplicationMassique(mt)
        .SommeMassique(
            PABC[4].MultiplicationMassique(tC));
    }
    else{ //deg4
        PABC.push_back(
            P[2].MultiplicationMassique(mt)
            .SommeMassique(P[3].MultiplicationMassique(tC))
        );
        PABC.push_back(
            P[3].MultiplicationMassique(mt)
            .SommeMassique(P[4].MultiplicationMassique(tC))
        );
    
        // Étage 2 : 3 points  (PABC[0..3])
        PABC.push_back(PABC[0].MultiplicationMassique(mt)
            .SommeMassique(PABC[1].MultiplicationMassique(tC)));
        PABC.push_back(PABC[1].MultiplicationMassique(mt)
            .SommeMassique(PABC[2].MultiplicationMassique(tC)));
        PABC.push_back(PABC[2].MultiplicationMassique(mt)
            .SommeMassique(PABC[3].MultiplicationMassique(tC)));
    
        // Étage 3 : 2 points  (PABC[4..6])
        PABC.push_back(PABC[4].MultiplicationMassique(mt)
            .SommeMassique(PABC[5].MultiplicationMassique(tC)));
        PABC.push_back(PABC[5].MultiplicationMassique(mt)
            .SommeMassique(PABC[6].MultiplicationMassique(tC)));
    
        // Étage 4 : point final  (PABC[7..8])
        return PABC[7].MultiplicationMassique(mt)
            .SommeMassique(PABC[8].MultiplicationMassique(tC));
    }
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
double calculerB_h1(courbeC P)
{
    int degre = P.points.size() - 1;

    vector<double> binom;
    if      (degre == 2) binom = {1, 2, 1};
    else if (degre == 3) binom = {1, 3, 3, 1};
    else if (degre == 4) binom = {1, 4, 6, 4, 1};

    double ws = 0.0;
    for (int k = 0; k <= degre; k++)
        ws += binom[k] * P.points[k].getCW().getX();

    cout << "ws = " << ws << endl;

    if (fabs(ws) < 1e-12) return 1.0;

    if (degre == 2) {
        return sqrt(1.0 / ws);
    }
    else if (degre == 3) {
        return cbrt(-1.0 / ws);
    }
    else if (degre == 4) {

        return pow(1.0 / fabs(ws), 0.25);
    }

    return 1.0;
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
// première sous courbe
// ─────────────────────────────────────────────────────────────────
courbeC sousCourbeH1(courbeC P) {
    vector<PointMassique> LstPM;
    double b;
    if(P.points.size()-1==2){ //degree 2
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
    else if (P.points.size()-1== 3) { //degree3
        b = calculerB_h1(P);

    
        Complexe bC(b, 0.0);
        Complexe mb(-b, 0.0);       
        Complexe b2 = bC.Multiplication(bC);
        Complexe mb3 = mb.Multiplication(b2);
        Complexe deux(2.0, 0.0);
        Complexe trois(3.0, 0.0);
    
        // Q0 = P0
        LstPM.push_back(P.points[0]);
    
        // Q1 = -b ⊙ (P0 ⊕ P1)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1])
            .MultiplicationMassique(mb)
        );
    
        // Q2 = b² ⊙ (P0 ⊕ 2⊙P1 ⊕ P2)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(deux))
            .SommeMassique(P.points[2])
            .MultiplicationMassique(b2)
        );
    
        // Q3 = -b³ ⊙ (P0 ⊕ 3⊙P1) ⊕ -b³ ⊙ (3⊙P2 ⊕ P3)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(trois))
            .MultiplicationMassique(mb3)
            .SommeMassique(
                P.points[2].MultiplicationMassique(trois)
                .SommeMassique(P.points[3])
                .MultiplicationMassique(mb3)
            )
        );
    }
    else if (P.points.size()-1 == 4) {
        b = calculerB_h1(P);
    
        Complexe bC(b, 0.0);
        Complexe b2 = bC.Multiplication(bC);
        Complexe b3 = b2.Multiplication(bC);
        Complexe b4 = b3.Multiplication(bC);
        Complexe deux(2.0, 0.0);
        Complexe trois(3.0, 0.0);
        Complexe quatre(4.0, 0.0);
        Complexe six(6.0, 0.0);
    
        // Q0 = P0
        LstPM.push_back(P.points[0]);
    
        // Q1 = b ⊙ (P0 ⊕ P1)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1])
            .MultiplicationMassique(bC)
        );
    
        // Q2 = b² ⊙ (P0 ⊕ 2⊙P1 ⊕ P2)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(deux))
            .SommeMassique(P.points[2])
            .MultiplicationMassique(b2)
        );
    
        // Q3 = b³ ⊙ (P0 ⊕ 3⊙P1 ⊕ 3⊙P2) ⊕ b³ ⊙ P3
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(trois))
            .SommeMassique(P.points[2].MultiplicationMassique(trois))
            .MultiplicationMassique(b3)
            .SommeMassique(
                P.points[3]
                .MultiplicationMassique(b3)
            )
        );
    
        // Q4 = b⁴ ⊙ (P0 ⊕ 4⊙P1 ⊕ 6⊙P2) ⊕ b⁴ ⊙ (4⊙P3 ⊕ P4)
        LstPM.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(quatre))
            .SommeMassique(P.points[2].MultiplicationMassique(six))
            .MultiplicationMassique(b4)
            .SommeMassique(
                P.points[3].MultiplicationMassique(quatre)
                .SommeMassique(P.points[4])
                .MultiplicationMassique(b4)
            )
        );
    }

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
// sous-courbe R via h2
// Q0 = a² ⊙ (P0 ⊕ 2⊙P1 ⊕ P2)
// Q1 = a  ⊙ (P1 ⊕ P2)
// Q2 = P2
// ─────────────────────────────────────────────────────────────────
courbeC sousCourbeH2(courbeC P) {
    double a = calculerA_h2(P); //a = bh1
    Complexe aC(a, 0.0);
    Complexe ma(-a,0.0);
    Complexe a2 = aC.Multiplication(aC);
    Complexe ma3 = ma.Multiplication(a2); // -a³
    vector<PointMassique> LstPM2;
    Complexe deux(2.0, 0.0);
    int degre=P.points.size()-1;
    Complexe trois(3.0, 0.0);

    if(degre==2){
        LstPM2.push_back( P.points[0]
        .SommeMassique(P.points[1].MultiplicationMassique(deux))
        .SommeMassique(P.points[2])
        .MultiplicationMassique(a2));

        LstPM2.push_back( P.points[1]
        .SommeMassique(P.points[2])
        .MultiplicationMassique(aC));

        LstPM2.push_back( P.points[2]);

    }
    else if(degre == 3){

        // R0 = -a³ ⊙ ((P0 ⊕ 3⊙P1) ⊕ (3⊙P2 ⊕ P3))
        LstPM2.push_back(
            P.points[0]
            .SommeMassique(
                P.points[1].MultiplicationMassique(trois)
            )
            .MultiplicationMassique(ma3)
            .SommeMassique(
                P.points[2].MultiplicationMassique(trois)
                .SommeMassique(P.points[3])
                .MultiplicationMassique(ma3)
            )
        );
    
        // R1 = a² ⊙ (P1 ⊕ 2⊙P2 ⊕ P3)
        LstPM2.push_back(
            P.points[1]
            .SommeMassique(
                P.points[2].MultiplicationMassique(deux)
            )
            .SommeMassique(P.points[3])
            .MultiplicationMassique(a2)
        );
    
        // R2 = -a ⊙ (P2 ⊕ P3)
        LstPM2.push_back(
            P.points[2]
            .SommeMassique(P.points[3])
            .MultiplicationMassique(ma)
        );
    
        // R3 = P3
        LstPM2.push_back(P.points[3]);
    }
    else if (degre == 4) {
        Complexe a4 = a2.Multiplication(a2);
        Complexe a3 = a2.Multiplication(aC);
        Complexe quatre(4.0, 0.0);
        Complexe six(6.0, 0.0);
    
        // R0 = a⁴ ⊙ (P0 ⊕ 4⊙P1 ⊕ 6⊙P2) ⊕ a⁴ ⊙ (4⊙P3 ⊕ P4)
        LstPM2.push_back(
            P.points[0]
            .SommeMassique(P.points[1].MultiplicationMassique(quatre))
            .SommeMassique(P.points[2].MultiplicationMassique(six))
            .MultiplicationMassique(a4)
            .SommeMassique(
                P.points[3].MultiplicationMassique(quatre)
                .SommeMassique(P.points[4])
                .MultiplicationMassique(a4)
            )
        );
    
        // R1 = a³ ⊙ (P1 ⊕ 3⊙P2 ⊕ 3⊙P3) ⊕ a³ ⊙ P4
        LstPM2.push_back(
            P.points[1]
            .SommeMassique(P.points[2].MultiplicationMassique(trois))
            .SommeMassique(P.points[3].MultiplicationMassique(trois))
            .MultiplicationMassique(a3)
            .SommeMassique(
                P.points[4]
                .MultiplicationMassique(a3)
            )
        );
    
        // R2 = a² ⊙ (P2 ⊕ 2⊙P3 ⊕ P4)
        LstPM2.push_back(
            P.points[2]
            .SommeMassique(P.points[3].MultiplicationMassique(deux))
            .SommeMassique(P.points[4])
            .MultiplicationMassique(a2)
        );
    
        // R3 = a ⊙ (P3 ⊕ P4)
        LstPM2.push_back(
            P.points[3]
            .SommeMassique(P.points[4])
            .MultiplicationMassique(aC)
        );
    
        // R4 = P4
        LstPM2.push_back(P.points[4]);
    }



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
    for(int i=0;i<=P.points.size()-1;i++){
        result.points.push_back(LstPM2[i]);
    }
    return result;
}

// Subdivision itérative 
vector<courbeC> subdiviserCourbe(courbeC courbeInit, int nbIterations) {
    vector<courbeC> courbes = {courbeInit}; //charge la courbe mère
int compt=0;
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

                tracePointsC(Q,cool); //trace point de contôle
                for (int i = 0; i <Q.points.size(); i++) {
                    Q.points[i].afficher();
                }
                cool.r=0.0,
                cool.g=1.0;
                cool.b=0.0;
                tracePointsC(R,cool);
                cout<<"R controle :"<<endl;
                for (int i = 0; i <R.points.size(); i++) {
                    R.points[i].afficher();
                }
                string nom="sousCourbeQ_"+to_string(compt)+"_courbe_Initial"+to_string(courbeSelec);
                exportLatexCourbe(Q,nom);
                nom="sousCourbeR_"+to_string(compt)+"_courbe_Initial"+to_string(courbeSelec);
                exportLatexCourbe(R,nom);
                compt+=1;


            }
    
            nouvelles.push_back(Q);
            nouvelles.push_back(R);
        }

        courbes = nouvelles; //charge les nouvelle courbe créer dans la  liste
        cout << courbes.size() << " courbes" << endl;
    }

    return courbes;
}

vector<PointMassique> demiCercleDeg2(vector<PointMassique> LstPoint){
    double p0X,p0Y,p2X,p2Y,midX,midY,dx,dy,nx,ny,rayoncercleP2P0,p1X,p1Y,norme;

    p0X = LstPoint[0].getCP().getX();
    p0Y = LstPoint[0].getCP().getIY();
    
    p2X = LstPoint[2].getCP().getX();
    p2Y = LstPoint[2].getCP().getIY();
    
    // milieu
    midX = (p0X + p2X) / 2.0; //X Y milieu de P0 P2
    midY = (p0Y + p2Y) / 2.0;
    
    // vecteur P0 -> P2
    dx = p2X - p0X;
    dy = p2Y - p0Y;
    
    // rotation +90 si inverse -90
    nx = -dy/2;
    ny = dx/2;

    // point de contrôle
    p1X = midX + nx;
    p1Y = midY + ny;

    LstPoint[1].setCP( Complexe(p1X, p1Y));

    return LstPoint;

}


