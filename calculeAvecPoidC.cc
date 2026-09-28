#include "PointMassique.h"
#include "structures.h"
#include "printInfo.h"
#include "calculeCourbe.h"



PointMassique bezierComplexeDeg1(double t, Courbe courbe)
{
    auto& P = courbe.points;

    vector<Complexe> z; 
    vector<Complexe> w; 
    vector<Complexe> W; 
    for (int i=0;P.size()>i;i++)
        z.push_back (P[i].getCP());
    
    for (int i=0;P.size()>i;i++)
        w.push_back(P[i].getCW());

    for(int i=0;i<w.size();i++){
        if(w[i].isNull()){
            W.push_back(Complexe(1.0,0.0));
        }
        else{
            W.push_back(w[i]);
        }

    }

    double mt = 1.0 - t;

    // numérateur
    Complexe N =
        W[0].Multiplication(Complexe(mt,0))
        .Multiplication(z[0])
        .Somme(
            W[1].Multiplication(Complexe(t,0))
            .Multiplication(z[1])
        );

    // dénominateur
    Complexe D =
        w[0].Multiplication(Complexe(mt,0))
        .Somme(
            w[1].Multiplication(Complexe(t,0))
        );

    // division complexe
    Complexe zt = N.Division(D);
    
    // poids final = 1
    return PointMassique(zt, Complexe(1,0));
}

PointMassique bezierComplexeDeg2(double t, Courbe courbe)
{
    auto& P = courbe.points;
    vector<Complexe> z; 
    vector<Complexe> w; 
    vector<Complexe> W; 
    for (int i=0;P.size()>i;i++)
        z.push_back (P[i].getCP());
    
    for (int i=0;P.size()>i;i++)
        w.push_back(P[i].getCW());

    for(int i=0;i<w.size();i++){
        if(w[i].isNull()){
            W.push_back(Complexe(1.0,0.0));
        }
        else{
            W.push_back(w[i]);
        }

    }

    double mt = 1.0 - t;
    vector<Complexe> B;
    B.push_back(Complexe(mt*mt, 0));
    B.push_back(Complexe(2*t*mt, 0));
    B.push_back(Complexe(t*t, 0));

    // Dénominateur
    Complexe D=Complexe(0.0,0.0);
    for (int i=0;P.size()>i;i++)
        D = D.Somme(w[i].Multiplication(B[i]));
    
    Complexe N=Complexe(0.0,0.0);
    for (int i=0;P.size()>i;i++)
        N = N.Somme(W[i].Multiplication(B[i]).Multiplication(z[i]));

    // Si D est nul, on retourne un vecteur
    if (D.isNull()) {

        return PointMassique(N, Complexe(0,0));
    }

    Complexe zt = N.Division(D);
    return PointMassique(zt, Complexe(1,0));
}
void tracePoint(Courbe courbe,int indexC){
    
    glPointSize(6.0f);
    glBegin(GL_POINTS);
        for(int i=0;i<courbe.points.size();i++){
            if (!courbe.points[i].getCW().isNull()){
                if(i==pointSelec && courbeSelec==indexC){
                    glColor3f(0.0f, 1.0f, 0.0f);
                }
                else{
                    glColor3f(0.0f, 0.0f, 1.0f);
                }
                glVertex2f(courbe.points[i].getCP().getX(),courbe.points[i].getCP().getIY());
                //cout<<"Point"<<endl;
            }
        }
    glEnd();
}

PointMassique bezierComplexeDeg(double t, Courbe courbe)
{
    
    if(courbe.points.size()==2){
        return bezierComplexeDeg1(t, courbe);
    }
    else{
        return bezierComplexeDeg2(t, courbe);
    }


}

// Casteljau + PH : vrai Casteljau (gère les degrés 2, 3, 4)
PointMassique bezierComplexeAvecPH(double u, Courbe courbe)
{
    double t = changementPH(u, courbe.parametreHC);
    return bezierComplexe(t, courbe);
}


PointMassique bezierComplexeDegN(double t, const Courbe& courbe)
{
    const auto& P = courbe.points;
    int n = (int)P.size() - 1;
    double mt = 1.0 - t;

    Complexe N(0.0, 0.0);
    Complexe D(0.0, 0.0);

    double binom = 1.0;
    for (int i = 0; i <= n; i++)
    {
        if (i > 0)
            binom = binom * (n - i + 1) / i;      // C(n,i)

        Complexe b(binom * pow(t, i) * pow(mt, n - i), 0.0);

        Complexe w = P[i].getCW();
        Complexe W = w.isNull() ? Complexe(1.0, 0.0) : w;

        D = D.Somme(w.Multiplication(b));
        N = N.Somme(W.Multiplication(b).Multiplication(P[i].getCP()));
    }

    if (D.isNull())
        return PointMassique(N, Complexe(0.0, 0.0));

    return PointMassique(N.Division(D), Complexe(1.0, 0.0));
}

PointMassique bezierBernstein(double t, Courbe courbe)
{
    return bezierComplexeDegN(t, courbe);
}
