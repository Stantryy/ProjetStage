/*********************************************************/
/*                    openGL.cc                          */
/*********************************************************/
/*                                                       */
/*********************************************************/ 

/* inclusion des fichiers d'en-tete Glut */
#include <GL/glut.h>

#include <cmath>
#include <string.h>
#include <fstream>
#include <iostream>
using namespace std;
#include <stdio.h>
#include <stdlib.h>

#define Pi 3.141592654
///////////////////////////////
#include <vector>
using namespace std;

////////////////////////////
#include "structures.h"

#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "inversion.h"

/////////////////////:
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glut.h"
#include "imgui/backends/imgui_impl_opengl2.h"

bool imguiReady = false;
////////////////////
//complexe
vector<courbeC> courbesComplexe; // contiens les courbes à tracer
vector<PH> parametresHC; // contiens les courbes à tracer

vector<double> pX  ;
vector<double>  pY  ;
vector<double>  pWX ;
vector<double>  pWY ;
bool PComplexe=false;
bool tracePCQ=false;
bool tracePCI=true;
bool uneCourbe=false;
bool inversionOK=false;
int nbIter=0;
int pointSelec=0;
int courbeSelec=0;
Inversion inv;

int nbCourbe=0;
PH parametreHC;
vector<PointMassique> LstPoint;
bool okTxt = false;
int numCourbe=0;
int degre=2;
bool casteljauLineaire=false;
bool tracerAvecPoint=false;
///////////////////////////

bool changeMode=false; //activation ou non de changement de paramètre homographique
int mode=0; //numéro de preset du paramètre homographique choisie

float valMaxDist=0.0; // valeur de la distace max entre  2 points dans une courbe
int courbeSelect=0; //numéro de la courbe séléctionner
int pointSelect=0; //point de la courbe Sélectionner
bool courbeChange= false; // activation ou non du changement de selection d'une courbe
//////////////////////////////////
double alpha1=1.0;
double alphaQ=-alpha1+0.5;

double Scal=36;
double T=0.0;
double trX=0.0,trY=0.0,dist=0.;//,trZ=0.0 // pour ce déplacer sur le rendu
char presse; // pour la souris
int anglex=0,angley=0,x,y,xold,yold;

/* Prototype des fonctions */
void affichage();//  procedure a modifier en fonction de la scene
void reshape(int x,int y);
void idle();
void mouse(int bouton,int etat,int x,int y);
void mousemotion(int x,int y);
void init();
void drawGUI();

//-************************************************************
//
//  Procedure avec mise en file des sommets des primitives
//
//-***********************************************************

int main(int argc,char **argv)
{
  /* initialisation de glut et creation de la fenetre */
  glutInit(&argc,argv);
  glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
  glutInitWindowPosition(0,0);
  glutInitWindowSize(2200,2200);
  glutCreateWindow("bézier 2PH");
  /* Initialisation d'OpenGL */
  glClearColor(1.0,1.0,1.0,0.0);
  glColor3f(0.0,0.0,0.0);
  glPointSize(2.0);
  glEnable(GL_DEPTH_TEST);


   glColor3f(0.0,0.0,0.0);

   glEdgeFlag(GL_TRUE);
  glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER,GL_TRUE);

  glDisable(GL_LIGHTING);


  /* enregistrement des fonctions de rappel */
  init();
  //printTest();
  //printTestSommePM();
  //printTestMultiplicationPM();
  //printCalculCourbe();
  glutDisplayFunc(affichage);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMotionFunc(mousemotion);
  glutIdleFunc(affichage);
  
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  
  ImGui_ImplGLUT_Init();
  ImGui_ImplGLUT_InstallFuncs();
  
  ImGui_ImplOpenGL2_Init();
  ////////////:
  /* Entree dans la boucle principale glut */
  imguiReady = true;
  glutMainLoop();
  return 0;
}


void initParamH(int mode){
  double w1= LstPoint[1].getCW().getX();
  double w2= LstPoint[2].getCW().getX();

  parametresHC.clear();
  if(mode==0){

    parametreHC.a=(1-w1+sqrt(w1*w1-w2))/(1-2*w1+w2);
    parametreHC.b=(1-w1-sqrt(w1*w1-w2))/(1-2*w1+w2);
    parametreHC.c= 1.0;
    parametreHC.d= 1.0;

    parametresHC.push_back(parametreHC);

  }
  else if(mode==1){

    parametreHC.a=0.0;
    parametreHC.b=1.0/2.0;
    parametreHC.c= 2.0;
    parametreHC.d= 1.0;
    parametresHC.push_back(parametreHC);



  }
  else if(mode==2){
    
    parametreHC.a=1.0;
    parametreHC.b=1.0;
    parametreHC.c=2.0;
    parametreHC.d=1.0;
    parametresHC.push_back(parametreHC);

  }
  else if(mode==3){
    
    parametreHC.a=-1.0;
    parametreHC.b=1.0;
    parametreHC.c= 0.1;
    parametreHC.d= 0.1;
    parametresHC.push_back(parametreHC);

  }
  else{

    parametreHC.a=0.0;
    parametreHC.b=0.5;
    parametreHC.c= 2.0;
    parametreHC.d= 1.0;
    parametresHC.push_back(parametreHC);


    parametreHC.a=1.0;
    parametreHC.b=1.0;
    parametreHC.c=2.0;
    parametreHC.d=1.0;
    parametresHC.push_back(parametreHC);


  }

}




void reshape(int x,int y)
{
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  //taille de la scene
  double  Ortho=-150;
  glOrtho(-Ortho,Ortho,-Ortho,Ortho,-Ortho,Ortho);// fenetre
  glMatrixMode(GL_MODELVIEW);
  glViewport(0,0,x,y);
}

void mouse(int button, int state,int x,int y)
{
  /* si on appuie sur le bouton gauche */
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) 
  {
    presse = 1; /* le booleen presse passe a 1 (vrai) */
    xold = x; /* on sauvegarde la position de la souris */
    yold=y;
  }
  /* si on relache le bouton gauche */
  if (button == GLUT_LEFT_BUTTON && state == GLUT_UP) 
    presse=0; /* le booleen presse passe a 0 (faux) */
}

void mousemotion(int x,int y)
  {
    if (presse) // si le bouton gauche est presse 
    {

      anglex=anglex+(x-xold); 
      angley=angley+(y-yold);
      glutPostRedisplay(); 
    }
    
    xold=x; // sauvegarde des valeurs courante de le position de la souris 
    yold=y;
  }



/****************************************************************
 **                                                            **
 **                    Affichage de  la scene                  **
 **                                                            **
 ****************************************************************/

void openGL(double x, double y, double r0,double g0, double b0, double size)
{
  glColor3f(r0,g0,b0);	//initialisation de la couleur
	glPointSize(size);	// initialisation de la taille
	glBegin(GL_POINTS);	// on trace un point
	  glVertex2f(x,y);	// coordonnees du point
	glEnd();	// fin de glBegin
}

void ajoutCourbe(){
  courbeC cc;
  cc.couleur.r = 1.0;
  cc.couleur.g = 0.0;
  cc.couleur.b = 0.0;
  cc.inverser=false;

  cc.inv=inv;
  //cout<<"Point :"<<endl;

  for(int i=0;i<LstPoint.size();i++){
    LstPoint[i].afficher();
    cc.points.push_back(LstPoint[i]);
  }
  if(uneCourbe){
    courbesComplexe.clear();
  }

  courbesComplexe.push_back(cc);

}

void actualiseCourbe(){
  courbesComplexe[courbeSelec].points.clear();
  for(int i=0;i<LstPoint.size();i++){
    LstPoint[i].afficher();
    courbesComplexe[courbeSelec].points.push_back(LstPoint[i]);

  }



}

void initCourbe(int numCourbe) {
  if(courbesComplexe.size()>0){
    courbesComplexe.pop_back();
  }

  LstPoint.clear();
  double w1 = std::sqrt(
    2*std::sqrt(3) + 4*std::sqrt(2) + 2
  ) / 2.0;
  PComplexe=false;

  switch(numCourbe){
      case 0:
          cout << "Courbe 0" << endl;
         LstPoint.push_back(PointMassique(
          Complexe(1.0, 1.0),
          Complexe(0.0, 0.0)
        ));


        LstPoint.push_back(PointMassique(
            Complexe(0.0, 0.0),
            Complexe(1.0, 0.0)
          ));


          LstPoint.push_back(PointMassique(
            Complexe(1.0, -1.0),
            Complexe(0.0, 0.0)
          ));

          break;
      case 1:
          cout << "Courbe 1" << endl;

          LstPoint.push_back(PointMassique(
            Complexe(2.0, 0.0),
            Complexe(1.0, 0.0)
          ));
          LstPoint.push_back(PointMassique(
            Complexe(2.0, 2.0),
            Complexe(-sqrt(2)/2, 0.0)
          ));
        
          LstPoint.push_back(PointMassique(
            Complexe(0.0, 2.0),
            Complexe(1.0, 0.0)
          ));
          
          break;

      case 2:
          cout << "Courbe 2" << endl;
          LstPoint.push_back(PointMassique(
            Complexe(std::sqrt(2), 1.0),
            Complexe(1.0, 0.0)
          ));
          LstPoint.push_back(PointMassique(
            Complexe(
                ((std::sqrt(2)/2.0) - (std::sqrt(3)/3.0))*(3+std::sqrt(3)),
                1 + (1+std::sqrt(3))*(1-std::sqrt(2))
            ),
            Complexe(w1,0)
          ));
          LstPoint.push_back(PointMassique(
            Complexe(2.0 , -std::sqrt(3)),
            Complexe(1.0, 0.0)
          ));
          
          break;

      case 3: //demi cercle 
          cout << "Courbe 3" << endl;
          double p0X,p0Y,p2X,p2Y,midX,midY,dx,dy,nx,ny,rayoncercleP2P0,p1X,p1Y,norme;
          
          LstPoint.push_back(PointMassique(
            Complexe(-1.0, 0.0),
            Complexe(1.0, 0.0)
          ));

          LstPoint.push_back( PointMassique(
            Complexe(0.0, 0.0),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back(PointMassique(
            Complexe(1.0 , 0.0),
            Complexe(1.0, 0.0)
          ));

          p0X = LstPoint[0].getCP().getX();
          p0Y = LstPoint[0].getCP().getIY();
          
          p2X = LstPoint[2].getCP().getX();
          p2Y = LstPoint[2].getCP().getIY();
          
          // milieu
          midX = (p0X + p2X) / 2.0; //X Y milieu de P0 P2
          midY = (p0Y + p2Y) / 2.0;
          
          // vecteur P0 -> P2
          dx = p2X - p0X;
          dy = p2Y - p0Y;
          
          // rotation +90 si inverse -90
          nx = -dy/2;
          ny = dx/2;

          // point de contrôle
          p1X = midX + nx;
          p1Y = midY + ny;

          LstPoint[1].setCP( Complexe(p1X, p1Y));
          
          break;  

          case 4: // demi cercle
          cout << "Courbe 4" << endl;
      
          LstPoint.clear();
      
          for(int i = 0; i <= 2; i++) {
              LstPoint.push_back(
                  PointMassique(
                      Complexe(0, 0),
                      Complexe(0,0)
                  )
              );
          }
      
          LstPoint = demiCercleDeg2(LstPoint);
      
          break;

          case 5: 
          cout << "Courbe 5" << endl;

          
          LstPoint.push_back(PointMassique(
            Complexe(0.0, 0.0),
            Complexe(1.0, 0.0)
          ));

          LstPoint.push_back( PointMassique(
            Complexe(1.0/3.0, 0.0),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back(PointMassique(
            Complexe(0.0 , 0.0),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back(PointMassique(
            Complexe(0.0 , 1.0),
            Complexe(0.0, 0.0)
          ));

          
          break; 

          case 6: //fig12
          cout << "Courbe 6" << endl;
          
          LstPoint.push_back(PointMassique(
            Complexe(0.0, 0.0),
            Complexe(1.0, 0.0)
          ));

          LstPoint.push_back( PointMassique(
            Complexe(2.0, 0.0),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back(PointMassique(
            Complexe(0.0 , 2.0),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back(PointMassique(
            Complexe(0.0 , 0.0),
            Complexe(1.0, 0.0)
          ));

          
          break; 
          case 7: //fig13
          cout << "Courbe 7" << endl;

          LstPoint.push_back(PointMassique( //P0=P4
            Complexe(0.0 , 0.0),
            Complexe(1.0, 0.0)
          ));
          LstPoint.push_back(PointMassique( //P1
            Complexe(double(1.0/4.0),double(1.0/4.0)),
            Complexe(0.0, 0.0)
          ));

          LstPoint.push_back( PointMassique( //P2
            Complexe(0.0, 0.0),
            Complexe(0.0, 0.0)
          ));


          LstPoint.push_back(PointMassique( //P3
            Complexe(double(1.0/4.0),double(-1.0/4.0)),
            Complexe(0.0, 0.0)
          ));
          LstPoint.push_back(PointMassique( //P4=P0
            Complexe(0.0 , 0.0),
            Complexe(1.0, 0.0)
          ));

          
          break; 

          case 8:
          PComplexe=true;
          LstPoint.push_back(PointMassique(
            Complexe(2.0 , 0.0),
            Complexe(1.0, 0.0)
          ));
          LstPoint.push_back(PointMassique(
            Complexe(-2.0,0.0),
            Complexe(0.0, 1.0)
          ));
          break;
          
          case 9:
          PComplexe=true;
          LstPoint.push_back(
            PointMassique(
                Complexe(1,0),
                Complexe(1,0)
            )
          );
        
          LstPoint.push_back(
              PointMassique(
                  Complexe(0,0),
                  Complexe(0,0)
              )
          );
          
          LstPoint.push_back(
              PointMassique(
                  Complexe(-1,0),
                  Complexe(0,1) // i
              )
          );

          break;

          case 10:
          PComplexe=true;
          LstPoint.push_back(
            PointMassique(
                Complexe(0,2),
                Complexe(0,0)
            )
          );
        
          LstPoint.push_back(
              PointMassique(
                  Complexe(0,0),
                  Complexe(1,0)
              )
          );
          
          LstPoint.push_back(
              PointMassique(
                  Complexe(2,0),
                  Complexe(0,0) 
              )
          );

          break;

      default:
          cout << "Courbe inconnu" << endl;
          break;
  }
  //cout<<"deg "<< degre <<endl;
degre=LstPoint.size()-1;
pX.resize(degre + 1);
pY.resize(degre + 1);
pWX.resize(degre + 1);
pWY.resize(degre + 1);

for (int i = 0; i <= degre; i++) {
    pX[i]  = LstPoint[i].getCP().getX();
    pY[i]  = LstPoint[i].getCP().getIY();
    pWX[i] = LstPoint[i].getCW().getX();
    pWY[i] = LstPoint[i].getCW().getIY();
}

  ajoutCourbe();

}
void init()
{ 
  inv.zOmega = Complexe(0,0);
  inv.k = 2.0;
  initCourbe(0); //initialise les valeurs des points de contrôle des courbes
  initParamH(0);       

}   
GLuint courbeList = 2;


void compileCourbe()
{
    double xO=0.,yO=0.,xI=1.,yI=0.,xJ=0.,yJ=1.;

    glNewList(1, GL_COMPILE_AND_EXECUTE);
        trace_segment(xO,yO,xI,yI, 1.0,0.0,1.0, 2.0);
        trace_segment(xO,yO,xJ,yJ, 0.2,0.2,0.0, 2.0);
    glEndList();

    glNewList(courbeList, GL_COMPILE);

    // ── Copie de travail, l'original n'est jamais modifié ─────
    vector<courbeC> courbesAffichees = courbesComplexe;

    for (int i = 0; i < courbesAffichees.size(); i++) {
        if (courbesAffichees[i].inverser) {

            courbesAffichees[i] = inverserCourbe(courbesAffichees[i],courbesAffichees[i].inv);
        }
    }

    cout << "////////////////////////::" << endl;
    for(int i=0;i<courbesAffichees.size();i++){
        cout<<"Courbe "<<i<<" : "<<endl;
        for(int j=0;j<courbesAffichees[i].points.size();j++){
            cout<<"Point "<<j<<" "<<endl;
            courbesAffichees[i].points[j].afficher();
        }
    }

    if (PComplexe) {
        traceAvecPoidComplexe(courbesAffichees);
    }
    else {
        if (casteljauLineaire) {
            traceBezierHomogaphiqueNnLineaire(courbesAffichees, parametresHC);
        } else {
            traceBezierHomogaphiqueLineaire(courbesAffichees, nbIter);
        }
    }

    glEndList();
}


void drawGUI()
{
  ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_Once);

  ImGui::Begin("Controle Courbe");
  ImGui::SetWindowFontScale(1.3f); // 1.0 = normal

  ImGui::Text("Parametre HC");

  if (ImGui::SliderInt("mode", &mode, 0, 4))
  {
      initParamH(mode);
  
      compileCourbe();
  
      std::cout << "Mode changé : "
                << mode
                << std::endl;
  }

  if (ImGui::SliderInt("SelectionCourbe", &numCourbe, 0, 10))
  {
      initCourbe(numCourbe);
      compileCourbe();  
  }
  if (ImGui::SliderInt("Nombre D'iteration", &nbIter, 0, 4))
  {
      compileCourbe();

  }
  if (ImGui::SliderInt("Degrée", &degre, 1, 4))
  {
      compileCourbe();

  }

  if(ImGui::Button("Affiche debug")){
    okTxt = !okTxt;
  }
  ImGui::SameLine();

  if(ImGui::Button("PCI")){
    tracePCI = !tracePCI;
    compileCourbe();
  }
  ImGui::SameLine();

  if(ImGui::Button("PCQ")){
    tracePCQ = !tracePCQ;
    compileCourbe();

  }
  ImGui::SameLine();

  if(ImGui::Button("tracerAvecPoint")){
    tracerAvecPoint = !tracerAvecPoint;
    compileCourbe();

  }
  

  if(ImGui::Button("Linéaire")){
    casteljauLineaire = !casteljauLineaire;
    compileCourbe();

  }

  if(ImGui::CollapsingHeader("Vue")){

    if(ImGui::Button("+")){
      dist=dist+2.5;
      Scal=Scal+2.5;
      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("^")){
      trY-=0.25;  glutPostRedisplay(); 
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button("-")){
      dist=dist-2.5;
      Scal=Scal-2.5;
      glutPostRedisplay();
    }

    if(ImGui::Button("<")){
      trX-=0.25;  glutPostRedisplay();  

      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("V")){
      trY+=0.25;  glutPostRedisplay(); 
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button(">")){
      trX+=0.25;  glutPostRedisplay(); 


      glutPostRedisplay();
    }

    if(ImGui::Button("Reset Vue")){
      Scal = 12;
      trX = 0;
      trY = 0;
      anglex = 0;
      angley = 0;
      glutPostRedisplay();
    }


}
if (ImGui::CollapsingHeader("Point")) {

  if (ImGui::SliderInt("courbeSelec", &courbeSelec, 0, courbesComplexe.size()-1))
  {
    degre=courbesComplexe[courbeSelec].points.size()-1;
    LstPoint.clear();
    LstPoint=courbesComplexe[courbeSelec].points;

    pX.resize(degre + 1);
    pY.resize(degre + 1);
    pWX.resize(degre + 1);
    pWY.resize(degre + 1);

    for (int i = 0; i <= degre; i++) {
        pX[i]  = LstPoint[i].getCP().getX();
        pY[i]  = LstPoint[i].getCP().getIY();
        pWX[i] = LstPoint[i].getCW().getX();
        pWY[i] = LstPoint[i].getCW().getIY();
    }
    compileCourbe();

  }

  if(ImGui::Button("garde que les ajouts")){
    if (courbesComplexe.size() > nbCourbe) {
        courbesComplexe.resize(nbCourbe);
    }
    compileCourbe();
  }
  if(ImGui::Button("Reset LStCourbe")){
    nbCourbe=0;
  courbesComplexe.clear();
  initCourbe(numCourbe);
  compileCourbe();
  glutPostRedisplay();
  }

  if(ImGui::Button("supp")){

    if (!courbesComplexe.empty() && courbeSelec >= 0 && courbeSelec < courbesComplexe.size()){
        courbesComplexe.erase(courbesComplexe.begin() + courbeSelec);
        if(courbeSelec<nbCourbe){
          nbCourbe-=1;
        }
        compileCourbe();
        glutPostRedisplay();
    }

  }

  for (int i = 0; i <= degre; i++) {

      ImGui::Separator();
      ImGui::Text("P%d", i);

      ImGui::PushID(i);

      bool changed = false;

      changed |= ImGui::InputDouble("X", &pX[i], 0.01, 1.0, "%.4f");
      changed |= ImGui::InputDouble("Y", &pY[i], 0.01, 1.0, "%.4f");

      changed |= ImGui::InputDouble("WX", &pWX[i], 0.01, 1.0, "%.4f");
      changed |= ImGui::InputDouble("WY", &pWY[i], 0.01, 1.0, "%.4f");

      if(ImGui::Button("Selectionner")){
        pointSelec=i;
        compileCourbe();
        glutPostRedisplay();
      }

      ImGui::PopID();

      if (changed) {

        LstPoint[i].setCP(
            Complexe(pX[i], pY[i])
        );
    
        LstPoint[i].setCW(
            Complexe(pWX[i], pWY[i])
        );
    
        // recalcul uniquement du point automatique
        if (numCourbe == 4) {
            LstPoint = demiCercleDeg2(LstPoint);
    
            // sync GUI avec P1 recalculé
            for(int j = 0; j <= degre; j++) {
                pX[j]  = LstPoint[j].getCP().getX();
                pY[j]  = LstPoint[j].getCP().getIY();
                pWX[j] = LstPoint[j].getCW().getX();
                pWY[j] = LstPoint[j].getCW().getIY();
            }
        }
    

        glutPostRedisplay();
    }
  }

}

if (ImGui::CollapsingHeader("Inversion"))
{
    if (!courbesComplexe.empty() &&
        courbeSelec >= 0 &&
        courbeSelec < courbesComplexe.size())
    {
        courbeC& courbe = courbesComplexe[courbeSelec];

        bool changed = false;

        changed |= ImGui::Checkbox(
            "Activer inversion",
            &courbe.inverser
        );

        if (courbe.inverser)
        {
            ImGui::Separator();
            ImGui::Text("Parametres inversion");

            // récupérer les valeurs actuelles
            double omegaX = courbe.inv.zOmega.getX();
            double omegaY = courbe.inv.zOmega.getIY();

            changed |= ImGui::InputDouble(
                "Omega X",
                &omegaX,
                0.01, 1.0, "%.4f"
            );

            changed |= ImGui::InputDouble(
                "Omega Y",
                &omegaY,
                0.01, 1.0, "%.4f"
            );

            changed |= ImGui::InputDouble(
                "k",
                &courbe.inv.k,
                0.01, 1.0, "%.4f"
            );

            // réécriture du complexe si modifié
            if (changed)
            {
                courbe.inv.zOmega =
                    Complexe(omegaX, omegaY);
            }
        }
/*
        if (changed)
        {
            compileCourbe();
            glutPostRedisplay();
        }*/
    }
}

if(ImGui::Button("actualiser")){
  initParamH(mode);

  actualiseCourbe();
  compileCourbe();  
  glutPostRedisplay();


}


if(ImGui::Button("ajout")){
  initParamH(mode);
  nbCourbe+=1;
  ajoutCourbe();
  compileCourbe();  
  glutPostRedisplay();


}
  if(ImGui::Button("Quit")){
    exit(0);

  }
    ImGui::End();
}





void affichage(){

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // RESET PROJECTION
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    double Ortho = 150;

    glOrtho(-Ortho, Ortho,
             -Ortho, Ortho,
             -Ortho, Ortho);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // CAMERA
    glTranslatef(0.0,0.0,dist);


    glScalef(Scal,Scal,Scal);

    glTranslatef(-trX,trY,0.);
    glCallList(0);
    glCallList(1);

    glCallList(courbeList);
    // ---------- IMGUI ----------

    ImGui_ImplOpenGL2_NewFrame();

    ImGui_ImplGLUT_NewFrame();

    ImGui::NewFrame();

    drawGUI();

    ImGui::Render();

    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());

    // ---------------------------

    glutSwapBuffers();
    glutPostRedisplay();
}

