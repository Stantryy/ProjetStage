#include "Cornic.h"
#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "PointMassique.h"
#include "calculeAvecPoidC.h"
#include "exportData.h"

#include <cmath>
#include <vector>
#include <algorithm>

// ── Code de Freeman ──────────────────────────────────────────────
// 0=droite, 1=haut-droite, 2=haut, 3=haut-gauche,
// 4=gauche, 5=bas-gauche, 6=bas, 7=bas-droite
int codeFreeman(const Complexe& a, const Complexe& b){
    //calcue du vecteur ab
    double dx = b.getX()  - a.getX();
    double dy = b.getIY() - a.getIY();
    //calcule angle (-180;180)
    double angle = atan2(dy, dx) * 180.0 / M_PI;
    //angle [0;360[
    if (angle < 0) angle += 360.0;

    // quantifie en 8 directions
    int code = (int)((angle + 22.5) / 45.0) % 8;
    return code;
}

// ── Différence de direction entre deux codes Freeman ─────────────
// Retourne la différence angulaire en nombre de pas (0 à 4)
int diffFreeman(int c1, int c2)
{
    int diff = abs(c1 - c2);
    if (diff > 4) diff = 8 - diff;  // chemin le plus court sur le cercle
    return diff;
}

// ── Direction dominante d'un bras (majorité) ─────────────────────
int directionDominante(const vector<int>& codes)
{
    if (codes.empty()) return 0;

    // compte les occurrences de chaque code
    int compteur[8] = {0};
    for (int c : codes) compteur[c]++;

    // retourne le code majoritaire
    return max_element(compteur, compteur + 8) - compteur;
}

// ── k-cosine en un point Pi ──────────────────────────────────────
// Mesure de Rosenfeld-Johnston : cos de l'angle en Pi
// entre Pi-k et Pi+k
double kCosine(const vector<Complexe>& E, int i, int k)
{
    int n = E.size();
    int im = (i - k + n) % n;   // Pi-k  (circulaire)
    int ip = (i + k) % n;        // Pi+k

    // vecteurs depuis Pi
    double ax = E[im].getX()  - E[i].getX();
    double ay = E[im].getIY() - E[i].getIY();
    double bx = E[ip].getX()  - E[i].getX();
    double by = E[ip].getIY() - E[i].getIY();

    double normA = sqrt(ax*ax + ay*ay);
    double normB = sqrt(bx*bx + by*by);

    if (normA < 1e-10 || normB < 1e-10) return 1.0; // plat par défaut

    // cos(angle) = produit scalaire / (normA * normB)
    return (ax*bx + ay*by) / (normA * normB);
}

// ── Algorithme principal de Cornic ───────────────────────────────
void calculPointsDominantsCornic(courbeC& courbe, int k, double seuilCos,int indice,char *textePD){
    courbe.pointsDominants.clear();

    const auto& E = courbe.echantillons;
    int n = E.size();

    if (n < 2*k + 1) {
        courbe.pointsDominants.push_back(0);
        return;
    }

    // ── Étape 1 : codes de Freeman entre points consécutifs ──────
    vector<int> codes(n);
    for (int i = 0; i < n; i++) {
        codes[i] = codeFreeman(E[i], E[(i+1) % n]);
    }

    // ── Étape 2 : pour chaque point, calcul des bras ─────────────
    vector<double> courbureLocale(n, 0.0);

    for (int i = 0; i < n; i++) {

        // bras gauche : codes des k points avant Pi
        vector<int> brasGauche;
        for (int j = 1; j <= k; j++) {
            brasGauche.push_back(codes[(i - j + n) % n]);
        }

        // bras droit : codes des k points après Pi
        vector<int> brasDroit;
        for (int j = 0; j < k; j++) {
            brasDroit.push_back(codes[(i + j) % n]);
        }

        // direction dominante de chaque bras
        int dirG = directionDominante(brasGauche);
        int dirD = directionDominante(brasDroit);

        // courbure locale = différence de direction entre les deux bras
        courbureLocale[i] = diffFreeman(dirG, dirD);
    }

    // ── Étape 3 : k-cosine pour filtrage fin ─────────────────────
    vector<double> cosines(n);
    for (int i = 0; i < n; i++) {
        cosines[i] = kCosine(E, i, k); // calcule angle entre 2 vec (i,i-k) et (i,i+k)
    }

    // ── Étape 4 : sélection des candidats ────────────────────────
    // Point dominant si :
    //   - courbure locale > 0 (changement de direction)
    //   - k-cosine < seuil (angle suffisamment petit)
    vector<int> candidats;
    for (int i = 0; i < n; i++) {
        if (courbureLocale[i] > 0 && cosines[i] < seuilCos) {
            candidats.push_back(i);
        }
    }

    // ── Étape 5 : suppression des points adjacents ───────────────
    // Garde uniquement le point le plus "dominant" dans chaque groupe
    // de points proches (distance < k)
    vector<bool> garde(candidats.size(), true);

    for (int a = 0; a < (int)candidats.size(); a++) {
        if (!garde[a]) continue;
        for (int b = a+1; b < (int)candidats.size(); b++) {
            if (!garde[b]) continue;

            int dist = abs(candidats[a] - candidats[b]);
            if (dist > n/2) dist = n - dist;  // distance circulaire bien pour boucle

            if (dist < k) {
                // garde celui avec le cosine le plus petit (angle le plus marqué)
                if (cosines[candidats[a]] <= cosines[candidats[b]]) {
                    garde[b] = false;
                } else {
                    garde[a] = false;
                    break;
                }
            }
        }
    }

    for (int a = 0; a < (int)candidats.size(); a++) {
        if (garde[a]) {
            courbe.pointsDominants.push_back(candidats[a]);
        }
    }

    // Toujours garder au moins un point
    if (courbe.pointsDominants.empty()) {
        courbe.pointsDominants.push_back(0);
    }

    cout << "Points dominants trouvés : "
         << courbe.pointsDominants.size() << endl;
    for (int id : courbe.pointsDominants) {
        cout << "  i=" << id
             << " cos=" << cosines[id]
             << " courb=" << courbureLocale[id] << endl;
    }
    affichePointsDominants(courbe);
    double dtReel = 1.0 / (courbe.echantillons.size() - 1); // ou .size() si courbe fermée
    exportPointDominant(courbe, std::string("PDCornic") + textePD + std::to_string(indice), dtReel);

}

// ── Affichage OpenGL ─────────────────────────────────────────────
void affichePointsDominants(courbeC& courbe)
{
    glColor3f(0.0f, 1.0f, 0.0f);  // vert

    for (int id : courbe.pointsDominants) {
        if (id < 0 || id >= (int)courbe.echantillons.size()) continue;

        const Complexe& p = courbe.echantillons[id];
        glPushMatrix();
            glTranslatef(p.getX(), p.getIY(), 0.0);
            glutSolidSphere(0.01, 16, 16);
        glPopMatrix();
    }
}