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
#include "printInfo.h"
#include "traceBiblio.h"
/////////////////////:
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glut.h"
#include "imgui/backends/imgui_impl_opengl2.h"

bool imguiReady = false;
////////////////////
//complexe
vector<courbeC> courbesComplexe; // contiens les courbes à tracer
vector<PH> parametresHC; // contiens les courbes à tracer
bool tracePCQ=false;
bool tracePCI=true;
int nbIter=0;
PH parametreHC;
vector<PointMassique> LstPoint;
bool okTxt = false;
int numCourbe=0;
int degre=2;
bool casteljauLineaire=false;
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
int anglex,angley,x,y,xold,yold;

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

void actualiseCourbe(){
  courbeC cc;
  courbesComplexe.clear();
  cc.couleur.r = 1.0;
  cc.couleur.g = 0.0;
  cc.couleur.b = 0.0;
  cout<<"Point :"<<endl;

  for(int i=0;i<=degre;i++){
    LstPoint[i].afficher();
    cc.points.push_back(LstPoint[i]);

  }




  courbesComplexe.push_back(cc);

}

void initCourbe(int numCourbe) {
LstPoint.clear();
  double w1 = std::sqrt(
    2*std::sqrt(3) + 4*std::sqrt(2) + 2
  ) / 2.0;


  switch(numCourbe){
      case 0:
          cout << "Courbe 0" << endl;
          /*

          */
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

      case 3: //demi cercle //Problème de suitage avec la liste à fix demain
          cout << "Courbe 3" << endl;

          double p0X,p0Y,p2X,p2Y,midX,midY,dx,dy,nx,ny,rayoncercleP2P0,p1X,p1Y,norme;
          
          LstPoint.push_back(PointMassique(
            Complexe(-1.0, 0.0),
            Complexe(1.0, 0.0)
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



          LstPoint.push_back( PointMassique(
            Complexe(p1X, p1Y),
            Complexe(0.0, 0.0)
          ));
          
          break;  

      default:
          cout << "Courbe inconnu" << endl;
          break;
  }


  

  actualiseCourbe();


}
void init()
{ 
  initCourbe(0); //initialise les valeurs des points de contrôle des courbes
  initParamH(0);
  double xO=0.,yO=0.,xI=1.,yI=0.,xJ=0.,yJ=1.;
       

}   
GLuint courbeList = 1;


void compileCourbe()
{
    glNewList(courbeList, GL_COMPILE);
    if(casteljauLineaire){
      traceBezierHomogaphiqueLineaire(courbesComplexe,parametresHC);

    }
    else{
      traceBezierHomogaphiqueNnLineaire(courbesComplexe,nbIter);

    }

    

    glEndList();
}


void drawGUI()
{
  ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_Once);

  ImGui::Begin("Controle Courbe");

  ImGui::Text("Parametre HC");
  ImGui::SetWindowFontScale(1.5f); // 1.0 = normal

  if (ImGui::SliderInt("mode", &mode, 0, 4))
  {
      initParamH(mode);
  
      compileCourbe();
  
      std::cout << "Mode changé : "
                << mode
                << std::endl;
  }

  if (ImGui::SliderInt("SelectionCourbe", &numCourbe, 0, 4))
  {
      initCourbe(numCourbe);
      compileCourbe();  
  }
  if (ImGui::SliderInt("Nombre D'iteration", &nbIter, 0, 4))
  {
      compileCourbe();

  }
  if (ImGui::SliderInt("Degrée", &degre, 2, 4))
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

  if(ImGui::Button("Linéaire")){
    casteljauLineaire = !casteljauLineaire;
    compileCourbe();

  }



  

  if(ImGui::CollapsingHeader("Vue")){

    if(ImGui::Button("+")){
      dist=dist+1.5;
      Scal=Scal+1.5;
      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("^")){
      trY-=0.25;  glutPostRedisplay(); 
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button("-")){
      dist=dist-1.5;
      Scal=Scal-1.5;
      glutPostRedisplay();
    }

    if(ImGui::Button("<")){
      trX+=0.25;  glutPostRedisplay();  

      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("V")){
      trY+=0.25;  glutPostRedisplay(); 
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button(">")){
      trX-=0.25;  glutPostRedisplay(); 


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
if (ImGui::CollapsingHeader("Point")) { // a opti plus tard



  double p0X = LstPoint[0].getCP().getX();
  double p0Y = LstPoint[0].getCP().getIY();

  double p1X = LstPoint[1].getCP().getX();
  double p1Y = LstPoint[1].getCP().getIY();

  double p2X = LstPoint[2].getCP().getX();
  double p2Y = LstPoint[2].getCP().getIY();

  double p3X = LstPoint[3].getCP().getX();
  double p3Y = LstPoint[3].getCP().getIY();

  double p0WX = LstPoint[0].getCW().getX();
  double p0WY = LstPoint[0].getCW().getIY();

  double p1WX = LstPoint[1].getCW().getX();
  double p1WY = LstPoint[1].getCW().getIY();

  double p2WX = LstPoint[2].getCW().getX();
  double p2WY = LstPoint[2].getCW().getIY();

  double p3WX = LstPoint[3].getCW().getX();
  double p3WY = LstPoint[3].getCW().getIY();

  ImGui::Text("P0");
  ImGui::InputDouble("P0 X", &p0X, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P0 Y", &p0Y, 0.01, 1.0, "%.4f");

  ImGui::InputDouble("P0 WX", &p0WX, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P0 WY", &p0WY, 0.01, 1.0, "%.4f");

  ImGui::Separator();

  ImGui::Text("P1");
  ImGui::InputDouble("P1 X", &p1X, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P1 Y", &p1Y, 0.01, 1.0, "%.4f");

  ImGui::InputDouble("P1 WX", &p1WX, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P1 WY", &p1WY, 0.01, 1.0, "%.4f");

  ImGui::Separator();

  ImGui::Text("P2");
  ImGui::InputDouble("P2 X", &p2X, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P2 Y", &p2Y, 0.01, 1.0, "%.4f");

  ImGui::InputDouble("P2 WX", &p2WX, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P2 WY", &p2WY, 0.01, 1.0, "%.4f");

  ImGui::Text("P3");
  ImGui::InputDouble("P3 X", &p3X, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P3 Y", &p3Y, 0.01, 1.0, "%.4f");

  ImGui::InputDouble("P3 WX", &p3WX, 0.01, 1.0, "%.4f");
  ImGui::InputDouble("P3 WY", &p3WY, 0.01, 1.0, "%.4f");

    // Réécriture des points
    LstPoint[0].setCP(Complexe(p0X, p0Y));
    LstPoint[0].setCW(Complexe(p0WX, p0WY));
  
    LstPoint[1].setCP(Complexe(p1X, p1Y));
    LstPoint[1].setCW(Complexe(p1WX, p1WY));
  
    LstPoint[2].setCP(Complexe(p2X, p2Y));
    LstPoint[2].setCW(Complexe(p2WX, p2WY));
  
    LstPoint[3].setCP(Complexe(p3X, p3Y));
    LstPoint[3].setCW(Complexe(p3WX, p3WY));

  glutPostRedisplay();
}

if(ImGui::Button("actualiser")){
  initParamH(mode);

  actualiseCourbe();
  compileCourbe();  
  glutPostRedisplay();


}
  if(ImGui::Button("Quit")){
    exit(0);

  }
    ImGui::End();
}





void affichage()
{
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

    glRotatef(-anglex+angley,0.0,0.0,1.0);

    glScalef(Scal,Scal,Scal);
/*
    glRotatef(180,0.0,1.0,0.0);
    glRotatef(180,1.0,0.0,0.0);*/

    glTranslatef(-trX,trY,0.);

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

