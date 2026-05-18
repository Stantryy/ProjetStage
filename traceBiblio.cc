#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"


void tracePointsControleComplexe(int indiceCourbe,vector<courbeC> courbes, PH parametreHC)
{
    vector<PointMassique> PM = courbes[indiceCourbe].points;

    glColor3f(courbes[indiceCourbe].couleur.x,courbes[indiceCourbe].couleur.y,courbes[indiceCourbe].couleur.w);
    
    for (int i = 0; i < PM.size(); i++)
    {
        glPushMatrix();

        glTranslatef(PM[i].getCP().getX(), PM[i].getCP().getIY(), 0.0);

        glutSolidSphere(0.05, 16, 16);

        glPopMatrix();
    }
    courbeC Q = calculerQ(courbes[indiceCourbe], parametreHC);
    
    
    for (int i = 0; i < Q.points.size(); i++)
    {
        glColor3f(double(i) / double(Q.points.size()), 0.0, 1.0);
        glPushMatrix();
        glTranslatef(Q.points[i].getCP().getX(), Q.points[i].getCP().getIY(), 0.0);
        glutSolidSphere(0.05, 16, 16);
        glPopMatrix();
    }
    
    glLineWidth(2.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.0,0.0,1.0 );

    for (double u = 0.0; u <= 1; u += 0.001)
    {
        // Appliquer h(t) avant d'évaluer γ

        PointMassique p = bezierComplexe(u, Q);
        //p.afficher();
        if(!p.getCW().isNull())
            glVertex2f(p.getCP().getX(), p.getCP().getIY());
    }
    glEnd();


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

void traceBezierComplexe(int indiceCourbe, vector<courbeC> courbes, PH parametreHC)
{   
    glLineWidth(2.0);
    glBegin(GL_LINE_STRIP);
    glColor3f(courbes[indiceCourbe].couleur.x,courbes[indiceCourbe].couleur.y,courbes[indiceCourbe].couleur.w);
    for(int i = 0; i <= 1000; i++)
    {
        double u = i / 1000.0;
    
        double t = changementPH(u, parametreHC);
    
        PointMassique p =
            bezierComplexe(t, indiceCourbe, courbes);
    
        if(okTxt &&
          (i == 0 || i == 500 || i == 1000))
        {
            cout << "u = "
                 << u
                 << " | t = "
                 << t
                 << endl;
    
            p.afficher();
        }
    
        if(!p.getCW().isNull())
        {
            glVertex2f(
                p.getCP().getX(),
                p.getCP().getIY()
            );
        }
    }
    glEnd();
    tracePointsControleComplexe(indiceCourbe,courbes,parametreHC);

}