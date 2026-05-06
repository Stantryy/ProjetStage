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

  void printMode(bool changeMode,int modeselect,float alpha1,float b,float c,float d){ //affichage des états de sélection pour ne pas se perdre
    if(changeMode==true){
      cout<<"preset selection : Activer"<<endl; 
    }
    else{
      cout<<"preset selection : Désactiver "<<endl; 
  
    }
  
    cout<<"preset selectionner : "<<modeselect<<" / perset selectionner : a = "<<alpha1<<"/ b = "<<b<<"/ c = "<<c<<"/ d = "<<d<<endl; 
    glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */

  
  }

  void afficheValPoint(int courbeSelect, int pointSelect,vector<courbe> courbes){
    cout<<"X : "<<courbes[courbeSelect].points[pointSelect].x<<" Y : "<<courbes[courbeSelect].points[pointSelect].y<<" W : "<<courbes[courbeSelect].points[pointSelect].w<<endl;
    glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */
  
  }

void afficheLstPcCourbes(vector<courbe> courbes){
    for (int i = 0; i < courbes.size(); i++) {
        cout << "Courbe " << i << endl;
    
        for (int j = 0; j < courbes[i].points.size(); j++) {
          cout << courbes[i].points[j].x << ", "
          << courbes[i].points[j].y << ", "
          << courbes[i].points[j].w << endl;
        }
      }
}