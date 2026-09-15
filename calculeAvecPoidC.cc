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

PointMassique bezierComplexeAvecPH(double u, Courbe courbe)
{
    double t = changementPH(u, courbe.parametreHC);

    return bezierComplexeDeg(t, courbe);
}

