#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include "calculeAvecPoidC.h"

double nbPoints = 50.0;

// Envoie un sommet (a appeler UNIQUEMENT entre glBegin et glEnd)
void traceVertex(PointMassique p){
    if (!p.getCW().isNull())
        glVertex2f(p.getCP().getX(), p.getCP().getIY());
}

// Trace toute la courbe a partir de courbe.echantillons (tableau de Complexe)
void traceCourbe(Courbe& courbe, int indice){
    if (courbe.echantillons.empty())
        return;

    // glPointSize / glLineWidth interdits entre glBegin et glEnd
    if (tracerAvecPoint) {
        glPointSize(4);
        glBegin(GL_POINTS);
    } else {
        glLineWidth(2.0);
        glBegin(GL_LINE_STRIP);
    }

    if (courbeSelec == indice)
        glColor3f(courbe.couleur.r * 0.6,
                  courbe.couleur.g * 0.6,
                  courbe.couleur.b * 0.6);
    else
        glColor3f(1.0, 0.0, 0.0);

    for (size_t i = 0; i < courbe.echantillons.size(); i++)
        glVertex2f(courbe.echantillons[i].getX(),
                   courbe.echantillons[i].getIY());

    glEnd();
}

void traceAvecPoidComplexePH(Courbe& courbe, int indice){
    tracePoint(courbe, indice);

    courbe.echantillons.clear();

    for (int k = 0; k <= nbPoints; k++){
        double u = static_cast<double>(k) / nbPoints;
        PointMassique p = bezierComplexeAvecPH(u, courbe);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indice);
}


void traceAvecPoidComplexe(Courbe& courbe, int indice){
    tracePoint(courbe, indice);

    courbe.echantillons.clear();

    for (int k = 0; k <= nbPoints; k++){
        double u = k / nbPoints;
        PointMassique p = bezierComplexeDeg(u, courbe);

        if (k == 100 && okTxt)
            debugCourbeComplexe(courbe, u, p);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indice);
}


void tracePointsC(Courbe& courbe, Couleur cool){
    if (tracePCQ){
        glColor3f(cool.r, cool.g, cool.b);

        for (size_t i = 0; i < courbe.points.size(); i++){
            glPushMatrix();
            glTranslatef(courbe.points[i].getCP().getX(),
                         courbe.points[i].getCP().getIY(),
                         0.0);
            glutSolidSphere(0.02, 16, 16);
            glPopMatrix();
        }
    }
}


void tracePointsControleComplexe(int indiceCourbe, Courbe& courbe){
    vector<PointMassique> PM = courbe.points;

    if (tracePCI == true){
        glColor3f(1.0, 0.0, 0.0);

        for (size_t i = 0; i < PM.size(); i++){
            glPushMatrix();
            glTranslatef(PM[i].getCP().getX(), PM[i].getCP().getIY(), 0.0);
            glutSolidSphere(0.05, 8, 8);
            glPopMatrix();
        }
    }

    Courbe Q = calculerQ(courbe, courbe.parametreHC);

    cout << "Point Q -:" << endl;

    Q.points[0].afficher();
    Q.points[1].afficher();
    Q.points[2].afficher();

    cout << "/////////////////////////////////:" << endl;

    if (tracePCQ == true){
        for (size_t i = 0; i < Q.points.size(); i++){
            glColor3f(0.0, 0.0, 1.0);

            glPushMatrix();
            glTranslatef(Q.points[i].getCP().getX(),
                         Q.points[i].getCP().getIY(),
                         0.0);
            glutSolidSphere(0.05, 16, 16);
            glPopMatrix();
        }
    }
}


// Dessine une fleche de (x0,y0) vers (x1,y1)
static void dessineFleche(float x0, float y0, float x1, float y1,
                          float hw, float hl)
{
    glLineWidth(2.0f);

    glBegin(GL_LINES);
        glVertex2f(x0, y0);
        glVertex2f(x1, y1);
    glEnd();

    float angle = atan2(y1 - y0, x1 - x0);

    glBegin(GL_TRIANGLES);
        glVertex2f(x1, y1);
        glVertex2f(x1 - hl * cos(angle) + hw * sin(angle),
                   y1 - hl * sin(angle) - hw * cos(angle));
        glVertex2f(x1 - hl * cos(angle) - hw * sin(angle),
                   y1 - hl * sin(angle) + hw * cos(angle));
    glEnd();
}


void afficheT(double t, int indiceCourbe, Courbe& courbe){
    const float h = 0.001f;

    PointMassique p      = bezierComplexe(t,     indiceCourbe, courbe);
    PointMassique pMoins = bezierComplexe(t - h, indiceCourbe, courbe);
    PointMassique pPlus  = bezierComplexe(t + h, indiceCourbe, courbe);

    float dt = 2.0f * h;

    float px = p.getCP().getX();
    float py = p.getCP().getIY();

    // Position
    glColor3f(1, 0, 1);
    glPushMatrix();
    glTranslatef(px, py, 0.0);
    glutSolidSphere(0.02, 16, 16);
    glPopMatrix();

    // Vecteur vitesse
    float vx = (pPlus.getCP().getX()  - pMoins.getCP().getX())  / dt;
    float vy = (pPlus.getCP().getIY() - pMoins.getCP().getIY()) / dt;

    glColor3f(0, 1, 0);
    dessineFleche(px, py, px + vx, py + vy, 0.06f, 0.10f);

    // Vecteur acceleration
    float ax = (pPlus.getCP().getX()  - 2.0f * px + pMoins.getCP().getX())  / (h * h);
    float ay = (pPlus.getCP().getIY() - 2.0f * py + pMoins.getCP().getIY()) / (h * h);

    glColor3f(1, 0.5f, 0);
    dessineFleche(px, py, px + ax, py + ay, 0.05f, 0.08f);
}


void traceBezierHomogaphiqueLineaire(int indice, Courbe& courbe, int nbIter){
    traceBezierComplexe2(indice, courbe, nbIter);
}

void traceBezierHomogaphiqueNnLineaire(int indice, Courbe& courbe){
    traceBezierComplexe(indice, courbe);
}


void traceBezierComplexe(int indiceCourbe, Courbe& courbe){
    courbe.echantillons.clear();

    for (int i = 0; i <= nbPoints; i++){
        double u = i / nbPoints;
        double t = changementPH(u, courbe.parametreHC);

        PointMassique p = bezierComplexe(t, indiceCourbe, courbe);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indiceCourbe);

    tracePointsControleComplexe(indiceCourbe, courbe);
}


// Subdivision : un glBegin/glEnd par sous-courbe (couleurs differentes)
void traceBezierComplexe2(int indiceCourbe, Courbe& courbe, int nbIter){
    vector<Courbe> sousCorbes = subdiviserCourbe(courbe, nbIter);

    float couleurs[6][3] =
    {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 0.5f, 1.0f},
        {0.0f, 0.7f, 0.0f},
        {1.0f, 0.5f, 0.0f},
        {0.8f, 0.0f, 0.8f},
        {0.0f, 0.8f, 0.8f}
    };

    // on vide une seule fois avant de parcourir les sous-courbes
    courbe.echantillons.clear();

    float f = (courbeSelec == indiceCourbe) ? 0.6f : 1.0f;

    for (size_t j = 0; j < sousCorbes.size(); j++){
        float* col = couleurs[j % 6];

        if (tracerAvecPoint){
            glPointSize(4);
            glBegin(GL_POINTS);
        }
        else{
            glLineWidth(2.0);
            glBegin(GL_LINE_STRIP);
        }

        glColor3f(col[0] * f, col[1] * f, col[2] * f);

        for (int k = 0; k <= nbPoints; k++){
            double u = k / nbPoints;
            PointMassique p = bezierComplexe(u, sousCorbes[j]);

            courbe.echantillons.push_back(p.getCP());
            traceVertex(p);
        }
        glEnd();

        // Points de jonction
        PointMassique debut = bezierComplexe(0.0, sousCorbes[j]);
        PointMassique fin   = bezierComplexe(1.0, sousCorbes[j]);

        glColor3f(0.0f, 0.0f, 0.0f);
        glPointSize(6.0f);

        glBegin(GL_POINTS);
            if (!debut.getCW().isNull())
                glVertex2f(debut.getCP().getX(), debut.getCP().getIY());

            if (!fin.getCW().isNull())
                glVertex2f(fin.getCP().getX(), fin.getCP().getIY());
        glEnd();
    }
}


void trace_segment(double x0, double y0, double x1, double y1,
                   double red, double green, double blue, double size){
    glColor3f(red, green, blue);
    glLineWidth(size);

    glBegin(GL_LINES);
        glVertex2f(x0, y0);
        glVertex2f(x1, y1);
    glEnd();
}


void traceAvecPoidComplexeBernstein(Courbe& courbe, int indice)
{
    const int N = 1000;

    courbe.echantillons.clear();

    for (int k = 0; k <= N; k++){
        double u = (double)k / N;
        PointMassique p = bezierBernstein(u, courbe);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indice);
}


void traceAvecPoidComplexeCasteljau(Courbe& courbe, int indice)
{
    const int N = 1000;

    courbe.echantillons.clear();

    for (int k = 0; k <= N; k++){
        double u = (double)k / N;
        PointMassique p = bezierComplexe(u, courbe);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indice);
}


void traceAvecPoidComplexeBernsteinPH(Courbe& courbe, int indice){
    tracePoint(courbe, indice);

    courbe.echantillons.clear();

    for (int k = 0; k <= nbPoints; k++){
        double u = static_cast<double>(k) / nbPoints;
        double t = changementPH(u, courbe.parametreHC);

        PointMassique p = bezierBernstein(t, courbe);

        if (!p.getCW().isNull())
            courbe.echantillons.push_back(p.getCP());
    }
    traceCourbe(courbe, indice);
}