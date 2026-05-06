#include "printInfo.h"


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