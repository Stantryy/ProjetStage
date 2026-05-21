#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"


void tracePointsControleComplexe(int indiceCourbe,vector<courbeC> courbes, PH parametreHC){
    vector<PointMassique> PM = courbes[indiceCourbe].points;
    if(tracePCI==true){
        glColor3f(1.0,0.0,0.0); //Rouge
        
        for (int i = 0; i < PM.size(); i++){ //dessine les points de contrôle de initiaux
            glPushMatrix();

            glTranslatef(PM[i].getCP().getX(), PM[i].getCP().getIY(), 0.0);

            glutSolidSphere(0.05, 16, 16);

            glPopMatrix();
        }
    }
    courbeC Q = calculerQ(courbes[indiceCourbe], parametreHC);
    cout<<"Point Q -:"<<endl;
    Q.points[0].afficher();
    Q.points[1].afficher();
    Q.points[2].afficher();
    cout<<"/////////////////////////////////:"<<endl;

    if(tracePCQ==true){
    
    
    
        for (int i = 0; i < Q.points.size(); i++){ //trace les points Q de la couleur associé à la courbe
            glColor3f(0.0,0.0,1.0); //Rouge
            glPushMatrix();
            glTranslatef(Q.points[i].getCP().getX(), Q.points[i].getCP().getIY(), 0.0);
            glutSolidSphere(0.05, 16, 16);
            glPopMatrix();
        }
    }
    /*
    glLineWidth(2.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.0,1.0,0.0 );

    for (double u = 0.0; u <= 1; u += 0.001){ //trace la courbe avec les points Q 
        // Appliquer h(t) avant d'évaluer γ

        PointMassique p = bezierComplexe(u, Q);
        //p.afficher(); // point de la courbe de bézier calculer avec les points Q
        if(!p.getCW().isNull())
            glVertex2f(p.getCP().getX(), p.getCP().getIY());
    }
    glEnd();*/


}

/*
void afficheT(double t, int indiceCourbe,vector<courbe> courbes)
{
    const float h = 0.001f;

    PC p      = bezierMassique(t, indiceCourbe,courbes);


    PC pMoins = bezierMassique(t - h,  indiceCourbe,courbes);
    PC pPlus  = bezierMassique(t + h,  indiceCourbe,courbes);
    float dt = 2.0f * h;

    // ── Sphère (position) ────────────────────────────────────────────
    glColor3f(1, 0, 1);
    glPushMatrix();
        glTranslatef(p.x, p.y, 0.0);
        glutSolidSphere(0.05, 16, 16);
    glPopMatrix();

    // ── Vecteur vitesse (vert) ───────────────────────────────────────

    float vx = (pPlus.x - pMoins.x) / dt;
    float vy = (pPlus.y - pMoins.y) / dt;

    float ex = p.x + vx ;
    float ey = p.y + vy ;

    glColor3f(0, 1, 0);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(p.x, p.y);
        glVertex2f(ex,  ey);
    glEnd();
    {
        float angle = atan2(vy, vx);
        float hw = 0.06f, hl = 0.10f;
        glBegin(GL_TRIANGLES);
            glVertex2f(ex, ey);
            glVertex2f(ex - hl*cos(angle) + hw*sin(angle),
                       ey - hl*sin(angle) - hw*cos(angle));
            glVertex2f(ex - hl*cos(angle) - hw*sin(angle),
                       ey - hl*sin(angle) + hw*cos(angle));
        glEnd();
    }

    // ── Vecteur accélération (orange) ───────────────────────────────
    float ax = (pPlus.x - 2.0f * p.x + pMoins.x) / (h * h);
    float ay = (pPlus.y - 2.0f * p.y + pMoins.y) / (h * h);
    float bx = p.x + ax ;
    float by = p.y + ay ;

    glColor3f(1, 0.5f, 0);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(p.x, p.y);
        glVertex2f(bx,  by);
    glEnd();
    {
        float angle = atan2(ay, ax);
        float hw = 0.05f, hl = 0.08f;
        glBegin(GL_TRIANGLES);
            glVertex2f(bx, by);
            glVertex2f(bx - hl*cos(angle) + hw*sin(angle),
                       by - hl*sin(angle) - hw*cos(angle));
            glVertex2f(bx - hl*cos(angle) - hw*sin(angle),
                       by - hl*sin(angle) + hw*cos(angle));
        glEnd();
    }
}
*/

void traceBezierHomogaphiqueLineaire(vector<courbeC> courbesComplexe,vector<PH> parametresHC){
    
    for (int i = 0; i < courbesComplexe.size(); i++){
        for (int j = 0; j < parametresHC.size(); j++){
            traceBezierComplexe(i, courbesComplexe, parametresHC[j]);


        }
    }
}

void traceBezierComplexe(int indiceCourbe, vector<courbeC> courbes, PH parametreHC){   
    glLineWidth(2.0);
    //glBegin(GL_LINE_STRIP);
    glPointSize(4);
glBegin(GL_POINTS);
    glColor3f(1.0,0.0,1.0); //couleur courbe avec les points P initiaux ROUGE
    for(int i = 0; i <= 100; i++){

        double u = i / 100.0;
        double t = changementPH(u, parametreHC);
    
        PointMassique p =bezierComplexe(t, indiceCourbe, courbes); // calcule point de la courbe de bézier avec les points de controle initiaux
        /*
        cout << "u = "
                 << u
                 << " | t = "
                 << t
                 << endl;
        p.getCP().afficher();
        if(okTxt && (i == 0 || i == 500 || i == 1000)){
            cout << "u = "
                 << u
                 << " | t = "
                 << t
                 << endl;
    
            p.afficher();
        }*/
        
        if(!p.getCW().isNull()){
            glVertex2f(
                p.getCP().getX(),
                p.getCP().getIY()
            );
        }
    }
    glEnd();
    tracePointsControleComplexe(indiceCourbe,courbes,parametreHC);

}