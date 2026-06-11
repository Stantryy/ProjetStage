#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include "calculeAvecPoidC.h"
void traceAvecPoidComplexe(vector<courbeC> courbesComplexe){
    for (int j = 0; j < courbesComplexe.size(); j++)
    {
        tracePoint(courbesComplexe[j],j);

        if(tracerAvecPoint){
            glPointSize(4);
            glBegin(GL_POINTS);
        }
        else{
            glLineWidth(2.0);
            glBegin(GL_LINE_STRIP);
        }
        if(courbeSelec==j){
            glColor3f(0.0,1.0,1.0);
        }
        else{
            glColor3f(1.0,0.0,0.0);
        }

        for (int k = 0; k <= 200; k++) {
            double u = k / 200.0;
            PointMassique p = bezierComplexeDeg(u, courbesComplexe[j]);
            if(k==100 && okTxt){
                debugCourbeComplexe(courbesComplexe[j],u,p);
            }
            if (!p.getCW().isNull()) {
                glVertex2f(
                    p.getCP().getX(),
                    p.getCP().getIY()
                );
            }
        }
        glEnd();

    }

}

void tracePointsC(courbeC courbe,Couleur cool){

    if(tracePCQ==true){
    
        for (int i = 0; i < courbe.points.size(); i++){ //trace les points Q de la couleur associé à la courbe
            glColor3f(cool.r,cool.g,cool.b); 
            glPushMatrix();
            glTranslatef(courbe.points[i].getCP().getX(), courbe.points[i].getCP().getIY(), 0.0);
            glutSolidSphere(0.02, 16, 16);
            glPopMatrix();
        }
    }

}
void tracePointsControleComplexe(int indiceCourbe,vector<courbeC> courbes, PH parametreHC){
    vector<PointMassique> PM = courbes[indiceCourbe].points;
    if(tracePCI==true){
        glColor3f(1.0,0.0,0.0); //Rouge
        
        for (int i = 0; i < PM.size(); i++){ //dessine les points de contrôle de initiaux
            glPushMatrix();

            glTranslatef(PM[i].getCP().getX(), PM[i].getCP().getIY(), 0.0);

            glutSolidSphere(0.05, 8, 8);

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

void traceBezierHomogaphiqueNnLineaire(vector<courbeC> courbesComplexe,vector<PH> parametresHC){
    
    for (int i = 0; i < courbesComplexe.size(); i++){
        for (int j = 0; j < parametresHC.size(); j++){
            traceBezierComplexe(i, courbesComplexe, parametresHC[j]);

        }
    }
}

void traceBezierHomogaphiqueLineaire(vector<courbeC> courbesComplexe,int nbIter){
    
    for (int i = 0; i < courbesComplexe.size(); i++){
            traceBezierComplexe2(i, courbesComplexe, nbIter);
    }
}

void traceBezierComplexe(int indiceCourbe, vector<courbeC> courbes, PH parametreHC){
    if(tracerAvecPoint){
        glPointSize(4);
        glBegin(GL_POINTS);
    }
    else{
        glLineWidth(2.0);
        glBegin(GL_LINE_STRIP);
    }
    if(courbeSelec==indiceCourbe){
        glColor3f(0.0,1.0,1.0);
    }
    else{
        glColor3f(1.0,0.0,1.0); //couleur courbe avec les points P initiaux ROUGE
    }


    for(int i = 0; i <= 100; i++){

        double u = i / 100.0;
        double t = changementPH(u, parametreHC);
    
        PointMassique p =bezierComplexe(t, indiceCourbe, courbes); // calcule point de la courbe de bézier avec les points de controle initiaux
        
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

void traceBezierComplexe2(int indiceCourbe, vector<courbeC> courbesComplexe,int nbIter){
    // Pour chaque courbe initiale, subdiviser et tracer

    vector<courbeC> sousCorbes = subdiviserCourbe(
        courbesComplexe[indiceCourbe], 
        nbIter
    );

    // Couleurs alternées pour visualiser les segments
    float couleurs[6][3] = {
        {1.0f, 0.0f, 0.0f},  // rouge
        {0.0f, 0.5f, 1.0f},  // bleu
        {0.0f, 0.7f, 0.0f},  // vert
        {1.0f, 0.5f, 0.0f},  // orange
        {0.8f, 0.0f, 0.8f},  // violet
        {0.0f, 0.8f, 0.8f},  // cyan
    };

    for (int j = 0; j < sousCorbes.size(); j++)
    {

        float* col = couleurs[j % 6]; //tourne sur 6 couleur sur une courbe
        if(tracerAvecPoint){
            glPointSize(4);
            glBegin(GL_POINTS);
        }
        else{
            glLineWidth(2.0);
            glBegin(GL_LINE_STRIP);
        }
        cout<<"courbeselec : "<<courbeSelec<<"/ indice courbe : "<<indiceCourbe<<endl;

        
        glColor3f(col[0], col[1], col[2]);

        for (int k = 0; k <= 200; k++) {
            double u = k / 200.0;
            PointMassique p = bezierComplexe(u, sousCorbes[j]);
            if(courbeSelec==indiceCourbe){
                glColor3f(0.0,1.0,1.0);
            }
            else{
                glColor3f(col[0], col[1], col[2]);
            }
            if (!p.getCW().isNull()) {
                glVertex2f(
                    p.getCP().getX(),
                    p.getCP().getIY()
                );
            }
        }
        glEnd();

        // Points de jonction entre segments
        PointMassique debut = bezierComplexe(0.0, sousCorbes[j]);
        PointMassique fin   = bezierComplexe(1.0, sousCorbes[j]);

        glColor3f(0.0f, 0.0f, 0.0f);
        glPointSize(6.0f);
        glBegin(GL_POINTS);
        if (!debut.getCW().isNull())
            glVertex2f(debut.getCP().getX(), debut.getCP().getIY());
        if (!fin.getCW().isNull())
            glVertex2f(fin.getCP().getX(),   fin.getCP().getIY());
        glEnd();
    }



}
void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size)
{
        glColor3f(red,green,blue);//initialisation de la couleur
	glLineWidth(size); // initialisation de la taille
	glBegin(GL_LINES); // on trace un segment
	  glVertex2f(x0,y0); // coordonnees du premier point
    glVertex2f(x1,y1); // coordonnees du dernier point 
	glEnd(); // fin de glBegin
}

