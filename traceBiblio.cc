#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"

void tracePointsControle(int indiceCourbe,vector<courbe> courbes)
{
    vector<PC> P = courbes[indiceCourbe].points;

    glColor3f(courbes[indiceCourbe].couleur.x,courbes[indiceCourbe].couleur.y,courbes[indiceCourbe].couleur.w);

    for (int i = 0; i < P.size(); i++)
    {
        glPushMatrix();

        glTranslatef(P[i].x, P[i].y, 0.0);

        glutSolidSphere(0.05, 16, 16);

        glPopMatrix();
    }
}

void traceBezier(int indiceCourbe,vector<courbe> courbes)
{

    glColor3f(1, 0, 1);
    glLineWidth(2.0);

    glBegin(GL_LINE_STRIP);

    for (float t = 0.0; t <= 1.0; t += 0.01)
    {
      PC p=bezier(t,indiceCourbe,courbes);
        glVertex2f(p.x,p.y);
    }

    glEnd();
    tracePointsControle(indiceCourbe,courbes);
}

void traceBezierCPH(int indiceCourbe,vector<courbe> courbes,float alpha ,float b,float c,float d) //trace bézier massique avec changement parametre homographique
{
    float a = alpha;



    glLineWidth(2.0);

    glBegin(GL_LINE_STRIP);

for (float u = 0.0; u <= 1; u += 0.01)
{     
    float t = h(u, a, b, c, d); 
    //cout<<"t homographique : "<<t<<endl;

    PC p = bezierCPH(t, indiceCourbe, courbes);

    // couleur dépend de u
    float r = u;
    float g = 0.2f;
    float bcol = 1.0f - u;

    glColor3f(r, g, bcol);

    glVertex2f(p.x, p.y);
}

glEnd();
    tracePointsControle(indiceCourbe,courbes);
}

void traceBezierMassique(int indiceCourbe,vector<courbe> courbes)
{
    glLineWidth(2.0);
    vector<PC> cacheCourbe;

    cacheCourbe.clear();

    for (float t = 0.0; t <= 1.0; t += 0.01)
    {
        cacheCourbe.push_back(bezierMassique(t, indiceCourbe,courbes));
    }

    float valMaxDist = 0.0;

    // calcule distance max entre 2 point
    for (size_t i = 1; i < cacheCourbe.size(); i++)
    {
        float dx = cacheCourbe[i].x - cacheCourbe[i-1].x;
        float dy = cacheCourbe[i].y - cacheCourbe[i-1].y;
        float D = sqrt(dx*dx + dy*dy);

        valMaxDist = max(valMaxDist, D);
    }

    // 2e passage : affichage
    glBegin(GL_LINE_STRIP);

    for (size_t i = 0; i < cacheCourbe.size(); i++)
    {
        if (i > 0)
        {
            float dx = cacheCourbe[i].x - cacheCourbe[i-1].x;
            float dy = cacheCourbe[i].y - cacheCourbe[i-1].y;
            float D = sqrt(dx*dx + dy*dy);

            float intensity = D / valMaxDist;
            glColor3f(intensity, 0, 1.0 - intensity);
        }

        glVertex2f(cacheCourbe[i].x, cacheCourbe[i].y);
    }

    glEnd();

    tracePointsControle(indiceCourbe,courbes);
}

void afficheT(float t, int indiceCourbe,vector<courbe> courbes)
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

void trace_segment(double x0, double y0,double x1, double y1, double red, double green, double blue, double size)
{
        glColor3f(red,green,blue);//initialisation de la couleur
	glLineWidth(size); // initialisation de la taille
	glBegin(GL_LINES); // on trace un segment
	  glVertex2f(x0,y0); // coordonnees du premier point
    glVertex2f(x1,y1); // coordonnees du dernier point 
	glEnd(); // fin de glBegin
}