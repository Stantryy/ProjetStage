#include "calculeCourbe.h"

PC bezier(float t, int indiceCourbe,vector<courbe> courbes) //bézier avec casteljau
{
    vector<PC> P = courbes[indiceCourbe].points;

    int n = P.size();

    // Algorithme de De Casteljau
    for (int k = 1; k < n; k++) {
        for (int i = 0; i < n - k; i++) {
            P[i].x = (1 - t) * P[i].x + t * P[i + 1].x;
            P[i].y = (1 - t) * P[i].y + t * P[i + 1].y;
        }
    }

    return P[0];
}

PC bezierMassique(float t, int indiceCourbe,vector<courbe> courbes) //bézier massqiue avec casteljau
{
    vector<PC> P = courbes[indiceCourbe].points;

    int n = P.size();

    for (int k = 1; k < n; k++) {
        for (int i = 0; i < n - k; i++) {

            double w1 = P[i].w;
            double w2 = P[i + 1].w;

            double x1 = P[i].x * w1;
            double y1 = P[i].y * w1;

            double x2 = P[i + 1].x * w2;
            double y2 = P[i + 1].y * w2;

            double w = (1 - t) * w1 + t * w2;

            P[i].x = ((1 - t) * x1 + t * x2) / w;
            P[i].y = ((1 - t) * y1 + t * y2) / w;
            P[i].w = w;
        }
    }



    return P[0];
}

PC bezierCPH(float t, int indiceCourbe, vector<courbe> courbes)
{
    vector<PC> P = courbes[indiceCourbe].points;
    int n = P.size();

    vector<PC> H(n);

    // passage en homogène
    for (int i = 0; i < n; i++) {
        H[i].x = P[i].x * P[i].w;
        H[i].y = P[i].y * P[i].w;
        H[i].w = P[i].w;
    }

    // De Casteljau homogène
    for (int k = 1; k < n; k++) {
        for (int i = 0; i < n - k; i++) {

            H[i].x = (1 - t) * H[i].x + t * H[i + 1].x;
            H[i].y = (1 - t) * H[i].y + t * H[i + 1].y;
            H[i].w = (1 - t) * H[i].w + t * H[i + 1].w;
        }
    }

    PC res;

    float w = H[0].w;

    const float eps = 1e-6;

    if (fabs(w) < eps) {
        //  cas point à l’infini (direction)
        res.x = H[0].x;
        res.y = H[0].y;
        res.w = 0.0f;

        
    }
    else {
        // cas normal affine
        res.x = H[0].x / w;
        res.y = H[0].y / w;
        res.w = 1.0f;
    }

    return res;
}

float h(float u, float a, float b, float c, float d){ // calcule du changement de paramètre homographique
    float num = (a*(1-u) + b*u);
    float denom = c*(1-u) + d*u;
    return  (num/ denom);
}