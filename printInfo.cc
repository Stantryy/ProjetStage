#include "printInfo.h"

#include "PointMassique.h"

void printTest(){
  std::cout << "test des complexes : " << std::endl;
  
  std::cout << "complexes A : " << std::endl;
  Complexe a =Complexe(0.0,1.2);
  a.afficher();

  std::cout << "complexe B : " << std::endl;
  Complexe b =Complexe(1.0,1.2);
  b.afficher();

  std::cout << "a*b : " << std::endl;
  Complexe c=a.Multiplication(b);
  c.afficher();

  std::cout << "Conjugée de A : " << std::endl;
  c=a.Conjugee();
  c.afficher();

  std::cout << "A+B: " << std::endl;
  c=a.Somme(b);
  c.afficher();

  std::cout << "Module de A : "<<a.Module() << std::endl;
  std::cout << "Argument de A : "<<a.Argument() << std::endl;

  std::cout << "A est null ? : "<<a.isNull() << std::endl;



}
void printTestSommePM(){
  // =============================
    // TEST 1 : deux vecteurs
    // =============================
    std::cout << "\nTEST 1 : Deux vecteurs\n";

    PointMassique v1(Complexe(2,3), Complexe(0,0));
    PointMassique v2(Complexe(1,-1), Complexe(0,0));

    PointMassique r1 = v1.SommeMassique(v2);
    r1.afficher();

    // attendu :
    // coordonnées : (3,2)
    // poids : (0,0)


    // =============================
    // TEST 2 : point + vecteur
    // =============================
    std::cout << "\nTEST 2 : Point + vecteur\n";

    PointMassique p1(Complexe(4,2), Complexe(2,0));
    PointMassique vec(Complexe(6,0), Complexe(0,0));

    PointMassique r2 = p1.SommeMassique(vec);
    r2.afficher();

    // translation = (6,0)/(2,0) = (3,0)
    // nouveau point = (7,2)
    // poids = (2,0)


    // =============================
    // TEST 3 : vecteur + point
    // =============================
    std::cout << "\nTEST 3 : Vecteur + Point\n";

    PointMassique r3 = vec.SommeMassique(p1);
    r3.afficher();

    // attendu pareil :
    // (7,2), poids (2,0)


    // =============================
    // TEST 4 : somme des poids nulle
    // =============================
    std::cout << "\nTEST 4 : Poids opposés\n";

    PointMassique a(Complexe(5,1), Complexe(2,0));
    PointMassique b(Complexe(1,1), Complexe(-2,0));

    PointMassique r4 = a.SommeMassique(b);
    r4.afficher();

    // vectNM = (4,0)
    // 2*(4,0) = (8,0)
    // poids = (0,0)


    // =============================
    // TEST 5 : cas général barycentre
    // =============================
    std::cout << "\nTEST 5 : Cas général\n";

    PointMassique c(Complexe(2,8), Complexe(2,0));
    PointMassique d(Complexe(8,2), Complexe(4,0));

    PointMassique r5 = c.SommeMassique(d);
    r5.afficher();

    // barycentre :
    // (2*2 + 4*8)/(2+4)
    // = (4+32)/6
    // = 6
    //
    // attendu :
    // coordonnées : (6,0)
    // poids : (6,0)

    //  24/6=4

}

void printTestMultiplicationPM(){
    std::cout << "\nTEST MULT 1\n";
  PointMassique p1(Complexe(4,2), Complexe(2,0));
  p1.MultiplicationMassique(Complexe(3,0)).afficher();
  // attendu : point (4,2), poids (6,0)

  std::cout << "\nTEST MULT 2\n";
  p1.MultiplicationMassique(Complexe(0,0)).afficher();
  // attendu : (0,0),(0,0)

  std::cout << "\nTEST MULT 3\n";
  PointMassique v(Complexe(2,3), Complexe(0,0));
  v.MultiplicationMassique(Complexe(2,0)).afficher();
  // attendu : (4,6),(0,0)
}

void printselectionEtat(bool courbeChange,int courbeSelect,int pointSelect){ //affichage des états de sélection pour ne pas se perdre
    if(courbeChange==true){
      cout<<"Courbe selection : Activer "<<endl; 
    }
    else{
      cout<<"Courbe selection : Désactiver "<<endl; 
  
    }
  
    cout<<"Courbe selectionner : "<<courbeSelect<<" / Point selectionner :"<<pointSelect<<endl; 
    glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */

  
  }

  void printMode(bool changeMode,int modeselect){ //affichage des états de sélection pour ne pas se perdre
    if(changeMode==true){
      cout<<"preset selection : Activer"<<endl; 
    }
    else{
      cout<<"preset selection : Désactiver "<<endl; 
  
    }
  
    cout<<"preset selectionner : "<<modeselect<<endl; 
    glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */

  
  }

  void afficheValPoint(int courbeSelect, int pointSelect,vector<courbe> courbes){
    cout<<"X : "<<courbes[courbeSelect].points[pointSelect].x<<" Y : "<<courbes[courbeSelect].points[pointSelect].y<<" W : "<<courbes[courbeSelect].points[pointSelect].w<<endl;
    glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */
  
  }

  void printCalculCourbe()
  {
      vector<courbeC> courbesComplexe;
      PH parametreHC;
  
      PointMassique P0, P1, P2;
      courbeC cc;
  
      cout << "\n==================================================" << endl;
      cout << "        INITIALISATION DES POINTS MASSIQUES       " << endl;
      cout << "==================================================\n" << endl;
  
      P0 = PointMassique(
          Complexe(std::sqrt(2), 1.0),
          Complexe(1.0, 0.0)
      );
  
      double poidsP1 = std::sqrt(
          2 * std::sqrt(3) + 4 * std::sqrt(2) + 2
      ) / 2.0;
  
      P1 = PointMassique(
          Complexe(
              ((std::sqrt(2) / 2.0) - (std::sqrt(3) / 3.0)) * (3 + std::sqrt(3)),
              1 + (1 + std::sqrt(3)) * (1 - std::sqrt(2))
          ),
          Complexe(poidsP1, 0)
      );
  
      P2 = PointMassique(
          Complexe(2.0, -std::sqrt(3)),
          Complexe(1.0, 0.0)
      );
  
      cout << "P0 :" << endl;
      P0.afficher();
  
      cout << "\nP1 :" << endl;
      P1.afficher();
  
      cout << "\nP2 :" << endl;
      P2.afficher();
  
      cout << "\n==================================================" << endl;
      cout << "        CREATION DE LA COURBE INITIALE            " << endl;
      cout << "==================================================\n" << endl;
  
      cc.couleur.r = 1.0;
      cc.couleur.g = 0.0;
      cc.couleur.b = 0.0;
  
      cc.points.push_back(P0);
      cc.points.push_back(P1);
      cc.points.push_back(P2);
  
      courbesComplexe.push_back(cc);
  
      cout << "Courbe créée avec 3 points de contrôle." << endl;
  
      cout << "\n==================================================" << endl;
      cout << "      CALCUL DES PARAMETRES HOMOGRAPHIQUES        " << endl;
      cout << "==================================================\n" << endl;
  
      double w1 = P1.getCW().getX();
      double w2 = P2.getCW().getX();
  
      cout << "w1 = " << w1 << endl;
      cout << "w2 = " << w2 << endl;
  
      double discriminant = w1 * w1 - w2;
  
      cout << "\nDiscriminant :" << endl;
      cout << "w1² - w2 = "
           << w1 << "^2 - " << w2
           << " = " << discriminant << endl;
  
           double racineDiscriminant = sqrt(discriminant);
  
      cout << "sqrt(w1² - w2) = "
           << racineDiscriminant << endl;
  
           double denominateur = (1 - 2 * w1 + w2);
  
      cout << "\nDénominateur commun :" << endl;
      cout << "1 - 2*w1 + w2 = "
           << denominateur << endl;
  
      parametreHC.a =
          (1 - w1 + racineDiscriminant) / denominateur;
  
      parametreHC.b =
          (1 - w1 - racineDiscriminant) / denominateur;
  
      parametreHC.c = 1.0;
      parametreHC.d = 1.0;
  
      cout << "\nParamètres homographiques :" << endl;
      cout << "a = " << parametreHC.a << endl;
      cout << "b = " << parametreHC.b << endl;
      cout << "c = " << parametreHC.c << endl;
      cout << "d = " << parametreHC.d << endl;
  
      cout << "\n==================================================" << endl;
      cout << "      CONVERSION EN COMPLEXES                     " << endl;
      cout << "==================================================\n" << endl;
  
      Complexe a(parametreHC.a, 0.0);
      Complexe b(parametreHC.b, 0.0);
      Complexe c(parametreHC.c, 0.0);
      Complexe d(parametreHC.d, 0.0);
  
      cout << "Complexe a : ";
      a.afficher();
  
      cout << "Complexe b : ";
      b.afficher();
  
      cout << "Complexe c : ";
      c.afficher();
  
      cout << "Complexe d : ";
      d.afficher();
  
      cout << "\n==================================================" << endl;
      cout << "      CALCUL DES DIFFERENCES                      " << endl;
      cout << "==================================================\n" << endl;
  
      Complexe ca =
          c.Somme(a.Multiplication(Complexe(-1, 0)));
  
      Complexe db =
          d.Somme(b.Multiplication(Complexe(-1, 0)));
  
      cout << "(c - a) =" << endl;
      ca.afficher();
  
      cout << "\n(d - b) =" << endl;
      db.afficher();
  
      Complexe deux(2, 0);
  
      cout << "\n==================================================" << endl;
      cout << "                CALCUL DE Q0                      " << endl;
      cout << "==================================================\n" << endl;
  
      cout << "Formule :" << endl;
      cout << "Q0 = (c-a)^2⊙P0 "
           << "⊕ 2a(c-a)⊙P1 "
           << "⊕ a^2⊙P2" << endl;
  
      Complexe coefQ0_P0 =
          ca.Multiplication(ca);
  
      Complexe coefQ0_P1 =
          deux.Multiplication(a).Multiplication(ca);
  
      Complexe coefQ0_P2 =
          a.Multiplication(a);
  
      cout << "\nCoefficient de P0 :" << endl;
      coefQ0_P0.afficher();
  
      cout << "\nCoefficient de P1 :" << endl;
      coefQ0_P1.afficher();
  
      cout << "\nCoefficient de P2 :" << endl;
      coefQ0_P2.afficher();
  
      PointMassique termeQ0_P0 =
          P0.MultiplicationMassique(coefQ0_P0);
  
      PointMassique termeQ0_P1 =
          P1.MultiplicationMassique(coefQ0_P1);
  
      PointMassique termeQ0_P2 =
          P2.MultiplicationMassique(coefQ0_P2);
  
      cout << "\nTerme P0 :" << endl;
      termeQ0_P0.afficher();
  
      cout << "\nTerme P1 :" << endl;
      termeQ0_P1.afficher();
  
      cout << "\nTerme P2 :" << endl;
      termeQ0_P2.afficher();
  
      PointMassique Q0 =
          termeQ0_P0
          .SommeMassique(termeQ0_P1)
          .SommeMassique(termeQ0_P2);
  
      cout << "\nRESULTAT FINAL Q0 :" << endl;
      Q0.afficher();
  
      cout << "\n==================================================" << endl;
      cout << "                CALCUL DE Q1                      " << endl;
      cout << "==================================================\n" << endl;
  
      cout << "Formule :" << endl;
      cout << "Q1 = (c-a)(d-b)⊙P0 "
           << "⊕ (bc-2ab+ad)⊙P1 "
           << "⊕ ab⊙P2" << endl;
  
      Complexe coefQ1 =
          b.Multiplication(c)
          .Somme(
              deux.Multiplication(a)
              .Multiplication(b)
              .Multiplication(Complexe(-1, 0))
          )
          .Somme(
              a.Multiplication(d)
          );
  
      Complexe coefQ1_P0 =
          ca.Multiplication(db);
  
      Complexe coefQ1_P2 =
          a.Multiplication(b);
  
      cout << "\nCoefficient P0 :" << endl;
      coefQ1_P0.afficher();
  
      cout << "\nCoefficient P1 :" << endl;
      coefQ1.afficher();
  
      cout << "\nCoefficient P2 :" << endl;
      coefQ1_P2.afficher();
  
      PointMassique termeQ1_P0 =
          P0.MultiplicationMassique(coefQ1_P0);
  
      PointMassique termeQ1_P1 =
          P1.MultiplicationMassique(coefQ1);
  
      PointMassique termeQ1_P2 =
          P2.MultiplicationMassique(coefQ1_P2);
  
      PointMassique Q1 =
          termeQ1_P0
          .SommeMassique(termeQ1_P1)
          .SommeMassique(termeQ1_P2);
  
      cout << "\nRESULTAT FINAL Q1 :" << endl;
      Q1.afficher();
  
      cout << "\n==================================================" << endl;
      cout << "                CALCUL DE Q2                      " << endl;
      cout << "==================================================\n" << endl;
  
      cout << "Formule :" << endl;
      cout << "Q2 = (d-b)^2⊙P0 "
           << "⊕ 2b(d-b)⊙P1 "
           << "⊕ b^2⊙P2" << endl;
  
      Complexe coefQ2_P0 =
          db.Multiplication(db);
  
      Complexe coefQ2_P1 =
          deux.Multiplication(b).Multiplication(db);
  
      Complexe coefQ2_P2 =
          b.Multiplication(b);
  
      cout << "\nCoefficient P0 :" << endl;
      coefQ2_P0.afficher();
  
      cout << "\nCoefficient P1 :" << endl;
      coefQ2_P1.afficher();
  
      cout << "\nCoefficient P2 :" << endl;
      coefQ2_P2.afficher();
  
      PointMassique termeQ2_P0 =
          P0.MultiplicationMassique(coefQ2_P0);
  
      PointMassique termeQ2_P1 =
          P1.MultiplicationMassique(coefQ2_P1);
  
      PointMassique termeQ2_P2 =
          P2.MultiplicationMassique(coefQ2_P2);
  
      PointMassique Q2 =
          termeQ2_P0
          .SommeMassique(termeQ2_P1)
          .SommeMassique(termeQ2_P2);
  
      cout << "\nRESULTAT FINAL Q2 :" << endl;
      Q2.afficher();
  
      cout << "\n==================================================" << endl;
      cout << "                RESULTAT FINAL                    " << endl;
      cout << "==================================================\n" << endl;
  
      cout << "Q0 :" << endl;
      Q0.afficher();
  
      cout << "\nQ1 :" << endl;
      Q1.afficher();
  
      cout << "\nQ2 :" << endl;
      Q2.afficher();
  
      courbeC result;
      result.couleur = cc.couleur;
      result.points = {Q0, Q1, Q2};
  
      cout << "\nNouvelle courbe générée avec succès." << endl;
  }

  void debugCourbeComplexe(const courbeC& courbe,double u,const PointMassique& p){
    cout << endl;
    cout << "========== DEBUG =========="<< endl;

    cout << "u = "<< u<< endl;

    for(size_t i = 0;i < courbe.points.size();i++){
        Complexe z =courbe.points[i].getCP();

        Complexe w =courbe.points[i].getCW();

        double module =sqrt(w.getX()*w.getX()+w.getIY()*w.getIY());

        double angleDeg =atan2(w.getIY(),w.getX())* 180.0 / M_PI;
        cout << endl;
        cout << "Point "<< i<< endl;
        cout << "Coordonnees : ";
        z.afficher();
        cout << "Poids : ";
        w.afficher();
        cout << "module = "<< module<< endl;
        cout << "arg = "<< angleDeg<< " deg"<< endl;
    }
    cout << endl;
    cout << "Point calcule :"<< endl;
    p.afficher();
    cout << "=========================="<< endl;
}