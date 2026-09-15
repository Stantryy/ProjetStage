#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include "calculeAvecPoidC.h"

double nbPoints = 50.0;


void traceCourbe(PointMassique p)
{
    if (!p.getCW().isNull())
    {
        glVertex2f(
            p.getCP().getX(),
            p.getCP().getIY()
        );
    }
}

void traceAvecPoidComplexePH(Courbe& courbe, int indice)
{
    tracePoint(courbe, indice);

    if (tracerAvecPoint)
    {
        glPointSize(4);
        glBegin(GL_POINTS);
    }
    else
    {
        glLineWidth(2.0);
        glBegin(GL_LINE_STRIP);
    }

    if (courbeSelec == indice)
    {
        glColor3f(
            courbe.couleur.r * 0.6,
            courbe.couleur.g * 0.6,
            courbe.couleur.b * 0.6
        );
    }
    else
    {
        glColor3f(1.0, 0.0, 0.0);
    }

    courbe.echantillons.clear();

    for (int k = 0; k <= nbPoints; k++){

        double u = static_cast<double>(k) / nbPoints;
        PointMassique p = bezierComplexeAvecPH(u, courbe);

        courbe.echantillons.push_back(p.getCP());

        traceCourbe(p);
    }

    glEnd();
}


void traceAvecPoidComplexe(Courbe& courbe, int indice)
{
    tracePoint(courbe, indice);

    if (tracerAvecPoint)
    {
        glPointSize(4);
        glBegin(GL_POINTS);
    }
    else
    {
        glLineWidth(2.0);
        glBegin(GL_LINE_STRIP);
    }

    if (courbeSelec == indice)
    {
        glColor3f(
            courbe.couleur.r * 0.6,
            courbe.couleur.g * 0.6,
            courbe.couleur.b * 0.6
        );
    }
    else
    {
        glColor3f(1.0, 0.0, 0.0);
    }

    courbe.echantillons.clear();

    for (int k = 0; k <= nbPoints; k++)
    {
        double u = k / nbPoints;

        PointMassique p =
            bezierComplexeDeg(u, courbe);

        courbe.echantillons.push_back(
            p.getCP()
        );

        if (k == 100 && okTxt)
        {
            debugCourbeComplexe(
                courbe,
                u,
                p
            );
        }

        traceCourbe(p);
    }

    glEnd();
}


void tracePointsC(Courbe& courbe, Couleur cool)
{
    if (tracePCQ)
    {
        glColor3f(
            cool.r,
            cool.g,
            cool.b
        );

        for (int i = 0; i < courbe.points.size(); i++)
        {
            glPushMatrix();

            glTranslatef(
                courbe.points[i].getCP().getX(),
                courbe.points[i].getCP().getIY(),
                0.0
            );

            glutSolidSphere(
                0.02,
                16,
                16
            );

            glPopMatrix();
        }
    }
}


void tracePointsControleComplexe(
    int indiceCourbe,
    Courbe& courbe
)
{
    vector<PointMassique> PM =
        courbe.points;

    if (tracePCI == true)
    {
        glColor3f(
            1.0,
            0.0,
            0.0
        );

        for (int i = 0; i < PM.size(); i++)
        {
            glPushMatrix();

            glTranslatef(
                PM[i].getCP().getX(),
                PM[i].getCP().getIY(),
                0.0
            );

            glutSolidSphere(
                0.05,
                8,
                8
            );

            glPopMatrix();
        }
    }

    Courbe Q =
        calculerQ(
            courbe,
            courbe.parametreHC
        );

    cout << "Point Q -:" << endl;

    Q.points[0].afficher();
    Q.points[1].afficher();
    Q.points[2].afficher();

    cout << "/////////////////////////////////:" << endl;

    if (tracePCQ == true)
    {
        for (int i = 0; i < Q.points.size(); i++)
        {
            glColor3f(
                0.0,
                0.0,
                1.0
            );

            glPushMatrix();

            glTranslatef(
                Q.points[i].getCP().getX(),
                Q.points[i].getCP().getIY(),
                0.0
            );

            glutSolidSphere(
                0.05,
                16,
                16
            );

            glPopMatrix();
        }
    }
}


void afficheT(
    double t,
    int indiceCourbe,
    Courbe& courbe
)
{
    const float h = 0.001f;

    PointMassique p =
        bezierComplexe(
            t,
            indiceCourbe,
            courbe
        );

    PointMassique pMoins =
        bezierComplexe(
            t - h,
            indiceCourbe,
            courbe
        );

    PointMassique pPlus =
        bezierComplexe(
            t + h,
            indiceCourbe,
            courbe
        );

    float dt = 2.0f * h;


    // --------------------------------------------------
    // Position
    // --------------------------------------------------

    glColor3f(1, 0, 1);

    glPushMatrix();

    glTranslatef(
        p.getCP().getX(),
        p.getCP().getIY(),
        0.0
    );

    glutSolidSphere(
        0.02,
        16,
        16
    );

    glPopMatrix();


    // --------------------------------------------------
    // Vecteur vitesse
    // --------------------------------------------------

    float vx =
        (
            pPlus.getCP().getX()
            -
            pMoins.getCP().getX()
        )
        / dt;

    float vy =
        (
            pPlus.getCP().getIY()
            -
            pMoins.getCP().getIY()
        )
        / dt;

    float ex =
        p.getCP().getX()
        + vx;

    float ey =
        p.getCP().getIY()
        + vy;


    glColor3f(
        0,
        1,
        0
    );

    glLineWidth(2.0f);

    glBegin(GL_LINES);

        glVertex2f(
            p.getCP().getX(),
            p.getCP().getIY()
        );

        glVertex2f(
            ex,
            ey
        );

    glEnd();


    {
        float angle =
            atan2(
                vy,
                vx
            );

        float hw = 0.06f;
        float hl = 0.10f;

        glBegin(GL_TRIANGLES);

            glVertex2f(
                ex,
                ey
            );

            glVertex2f(
                ex - hl * cos(angle)
                + hw * sin(angle),

                ey - hl * sin(angle)
                - hw * cos(angle)
            );

            glVertex2f(
                ex - hl * cos(angle)
                - hw * sin(angle),

                ey - hl * sin(angle)
                + hw * cos(angle)
            );

        glEnd();
    }


    // --------------------------------------------------
    // Vecteur accélération
    // --------------------------------------------------

    float ax =
        (
            pPlus.getCP().getX()
            -
            2.0f * p.getCP().getX()
            +
            pMoins.getCP().getX()
        )
        /
        (h * h);

    float ay =
        (
            pPlus.getCP().getIY()
            -
            2.0f * p.getCP().getIY()
            +
            pMoins.getCP().getIY()
        )
        /
        (h * h);

    float bx =
        p.getCP().getX()
        + ax;

    float by =
        p.getCP().getIY()
        + ay;


    glColor3f(
        1,
        0.5f,
        0
    );

    glLineWidth(2.0f);

    glBegin(GL_LINES);

        glVertex2f(
            p.getCP().getX(),
            p.getCP().getIY()
        );

        glVertex2f(
            bx,
            by
        );

    glEnd();


    {
        float angle =
            atan2(
                ay,
                ax
            );

        float hw = 0.05f;
        float hl = 0.08f;

        glBegin(GL_TRIANGLES);

            glVertex2f(
                bx,
                by
            );

            glVertex2f(
                bx - hl * cos(angle)
                + hw * sin(angle),

                by - hl * sin(angle)
                - hw * cos(angle)
            );

            glVertex2f(
                bx - hl * cos(angle)
                - hw * sin(angle),

                by - hl * sin(angle)
                + hw * cos(angle)
            );

        glEnd();
    }
}


void traceBezierHomogaphiqueLineaire(
    int indice,
    Courbe& courbe,
    int nbIter
)
{
    traceBezierComplexe2(
        indice,
        courbe,
        nbIter
    );
}

void traceBezierHomogaphiqueNnLineaire(int indice,Courbe& courbe){
    traceBezierComplexe(
        indice,
        courbe
    );
}


void traceBezierComplexe(
    int indiceCourbe,
    Courbe& courbe
)
{
    if (tracerAvecPoint)
    {
        glPointSize(4);
        glBegin(GL_POINTS);
    }
    else
    {
        glLineWidth(2.0);
        glBegin(GL_LINE_STRIP);
    }

    if (courbeSelec == indiceCourbe)
    {
        glColor3f(
            courbe.couleur.r * 0.6,
            courbe.couleur.g * 0.6,
            courbe.couleur.b * 0.6
        );
    }
    else
    {
        glColor3f(
            1.0,
            0.0,
            1.0
        );
    }

    courbe.echantillons.clear();

    for (int i = 0; i <= nbPoints; i++)
    {
        double u = i / nbPoints;

        double t = changementPH(
            u,
            courbe.parametreHC
        );

        if (i == 25)
{
    std::cout
        << "mode PH : "
        << courbe.parametreHC.a << ", "
        << courbe.parametreHC.b << ", "
        << courbe.parametreHC.c << ", "
        << courbe.parametreHC.d
        << " | u = " << u
        << " | t = " << t
        << std::endl;
}


        PointMassique p = bezierComplexe(
            t,
            indiceCourbe,
            courbe
        );

        courbe.echantillons.push_back(
            p.getCP()
        );

        if (!p.getCW().isNull())
        {
            glVertex2f(
                p.getCP().getX(),
                p.getCP().getIY()
            );
        }
    }

    glEnd();

    tracePointsControleComplexe(
        indiceCourbe,
        courbe
    );
}

void traceBezierComplexe2(
    int indiceCourbe,
    Courbe& courbe,
    int nbIter
)
{
    vector<Courbe> sousCorbes =
        subdiviserCourbe(
            courbe,
            nbIter
        );


    // --------------------------------------------------
    // Couleurs
    // --------------------------------------------------

    float couleurs[6][3] =
    {
        {1.0f, 0.0f, 0.0f},
        {0.0f, 0.5f, 1.0f},
        {0.0f, 0.7f, 0.0f},
        {1.0f, 0.5f, 0.0f},
        {0.8f, 0.0f, 0.8f},
        {0.0f, 0.8f, 0.8f}
    };


    // IMPORTANT :
    // on vide une seule fois avant
    // de parcourir les sous-courbes.

    courbe.echantillons.clear();


    for (
        int j = 0;
        j < sousCorbes.size();
        j++
    )
    {
        float* col =
            couleurs[j % 6];


        if (tracerAvecPoint)
        {
            glPointSize(4);
            glBegin(GL_POINTS);
        }
        else
        {
            glLineWidth(2.0);
            glBegin(GL_LINE_STRIP);
        }


        cout
            << "courbeselec : "
            << courbeSelec
            << "/ indice courbe : "
            << indiceCourbe
            << endl;


        glColor3f(
            col[0],
            col[1],
            col[2]
        );


        for (
            int k = 0;
            k <= nbPoints;
            k++
        )
        {
            double u =
                k / nbPoints;


            PointMassique p =
                bezierComplexe(
                    u,
                    sousCorbes[j]
                );


            // On conserve les échantillons
            // de toutes les sous-courbes.

            courbe.echantillons.push_back(
                p.getCP()
            );


            if (courbeSelec == indiceCourbe)
            {
                glColor3f(
                    col[0] * 0.6,
                    col[1] * 0.6,
                    col[2] * 0.6
                );
            }
            else
            {
                glColor3f(
                    col[0],
                    col[1],
                    col[2]
                );
            }


            traceCourbe(p);
        }


        glEnd();


        // --------------------------------------------------
        // Points de jonction
        // --------------------------------------------------

        PointMassique debut =
            bezierComplexe(
                0.0,
                sousCorbes[j]
            );

        PointMassique fin =
            bezierComplexe(
                1.0,
                sousCorbes[j]
            );


        glColor3f(
            0.0f,
            0.0f,
            0.0f
        );

        glPointSize(6.0f);

        glBegin(GL_POINTS);


        if (!debut.getCW().isNull())
        {
            glVertex2f(
                debut.getCP().getX(),
                debut.getCP().getIY()
            );
        }


        if (!fin.getCW().isNull())
        {
            glVertex2f(
                fin.getCP().getX(),
                fin.getCP().getIY()
            );
        }


        glEnd();
    }
}


void trace_segment(
    double x0,
    double y0,
    double x1,
    double y1,
    double red,
    double green,
    double blue,
    double size
)
{
    glColor3f(
        red,
        green,
        blue
    );

    glLineWidth(size);

    glBegin(GL_LINES);

        glVertex2f(
            x0,
            y0
        );

        glVertex2f(
            x1,
            y1
        );

    glEnd();
}