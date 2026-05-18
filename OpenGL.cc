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
PH parametreHC,parametreHC2;
PointMassique P0,P1,P2;
bool okTxt = false;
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
void clavier(unsigned char touche,int x,int y); 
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
  glutInitWindowSize(1000,1000);
  glutCreateWindow("bézier massique");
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
  glutKeyboardFunc(clavier);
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
  double w1= P1.getCW().getX();
  double w2= P2.getCW().getX();
  if(mode==0){

    parametreHC.a=(1-w1-sqrt(w1*w1-w2))/(1-2*w1+w2);
    parametreHC.b=(1-w1+sqrt(w1*w1-w2))/(1-2*w1+w2);
    parametreHC.c= 1.0;
    parametreHC.d= 1.0;

    parametreHC2.b=0.0;
    parametreHC2.c=0.0;
    parametreHC2.d=0.0;
    parametreHC2.a=0.0;

  }
  else if(mode==1){

    parametreHC.a=0.0;
    parametreHC.c= 2.0;
    parametreHC.d= 1.0;
    parametreHC.b=1.0/2.0;

    parametreHC2.b=0.0;
    parametreHC2.c=0.0;
    parametreHC2.d=0.0;
    parametreHC2.a=0.0;
  }
  else if(mode==2){

    parametreHC.b=1.0;
    parametreHC.c=2.0;
    parametreHC.d=1.0;
    parametreHC.a=1.0;

    parametreHC2.b=0.0;
    parametreHC2.c=0.0;
    parametreHC2.d=0.0;
    parametreHC2.a=0.0;
  }
  else{

    parametreHC.a=0.0;
    parametreHC.b=0.5;
    parametreHC.c= 2.0;
    parametreHC.d= 1.0;

    parametreHC2.a=1.0;
    parametreHC2.b=1.0;
    parametreHC2.c=2.0;
    parametreHC2.d=1.0;

  }

}

void changementCoubeGlobal(int indiceEnter){
  cout<<"numéro entrée"<<indiceEnter<<endl;

  if(courbeChange==true){
    courbeSelect=indiceEnter;

  }
  else if(changeMode==true){
    initParamH(indiceEnter);
    mode=indiceEnter;


  }
  else{
    pointSelect=indiceEnter;

  }
  printselectionEtat(courbeChange,courbeSelect,pointSelect);
  printMode(changeMode,indiceEnter);



}



void clavier(unsigned char touche,int x,int y)
{
  switch (touche)
    {
    case 'c' : //pour activer/Désactiver le mode changement de courbe a modifier
      if(courbeChange==false){
        courbeChange=true;
        changeMode=false;
      }
      else{
        courbeChange=false;
      }
      printselectionEtat(courbeChange,courbeSelect,pointSelect); //affichage de l'état des selections
      break;
    case 'm' :
      if(changeMode==false){
        changeMode=true;
        courbeChange=false;
      }
      else{
        changeMode=false;
      }
      printMode(changeMode,mode);


      break;
    case 'q' : /*la touche 'q' permet de quitter le programme */
        exit(0);
    case '+' : //zoom
      dist+=0.5;
      Scal=Scal+0.5;
      glutPostRedisplay();
      break;
    case '-' : // dézoom
      dist-=0.5;
      Scal=Scal-0.5;
      glutPostRedisplay();
      break;
    case 'e' : trX+=0.25;  glutPostRedisplay();  break; //pour se déplacer 
    case 's' : trX-=0.25;  glutPostRedisplay();  break;
    case 'd' : trY-=0.25;  glutPostRedisplay();  break;
    case 'f' : trY+=0.25;  glutPostRedisplay();  break;

    case 't' : T-=0.01;glutPostRedisplay();cout<<"t :"<<T<<endl;break;
    case 'T' : T+=0.01;glutPostRedisplay();cout<<"t :"<<T<<endl;break;

    case 'a' : alpha1-=0.1;initParamH(mode);glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;
    case 'A' : alpha1+=0.1;initParamH(mode);glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;

    case 'z' : alphaQ-=0.1;initParamH(mode);glutPostRedisplay();cout<<"q :"<<alphaQ<<endl;break;
    case 'Z' : alphaQ+=0.1;initParamH(mode);glutPostRedisplay();cout<<"Q :"<<alphaQ<<endl;break;
    
  
    //Pour le point de la courbe séléctionner
    /*
    case 'x' : courbes[courbeSelect].points[pointSelect].x -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier coordonnées X
    case 'X' : courbes[courbeSelect].points[pointSelect].x += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; 

    case 'y' : courbes[courbeSelect].points[pointSelect].y -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier coordonnées Y
    case 'Y' : courbes[courbeSelect].points[pointSelect].y += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;


    case 'w' : courbes[courbeSelect].points[pointSelect].w -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier poid w
    case 'W' : courbes[courbeSelect].points[pointSelect].w += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; */

    case '0' : changementCoubeGlobal(0);break; // attribue la valeur appuyer selon les fonctions activer
    case '1' : changementCoubeGlobal(1);break;
    case '2' : changementCoubeGlobal(2);break;
    case '3' : changementCoubeGlobal(3);break;
    case '4' : changementCoubeGlobal(4);break;
    case '5' : changementCoubeGlobal(5);break;
    case '6' : changementCoubeGlobal(6);break;
    case '7' : changementCoubeGlobal(7);break;
    case '8' : changementCoubeGlobal(8);break;
    case '9' : changementCoubeGlobal(9);break;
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
    if (presse) /* si le bouton gauche est presse */
    {
      /* on modifie les angles de rotation de l'objet
	 en fonction de la position actuelle de la souris et de la derniere
	 position sauvegardee */
      anglex=anglex+(x-xold); 
      angley=angley+(y-yold);
      glutPostRedisplay(); /* on demande un rafraichissement de l'affichage */
    }
    
    xold=x; /* sauvegarde des valeurs courante de le position de la souris */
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


void initCourbe() {

  courbeC cc;


  P0=PointMassique(
    Complexe(std::sqrt(2), 1.0),
    Complexe(1.0, 0.0)
  );

  double w1 = std::sqrt(
    2*std::sqrt(3) + 4*std::sqrt(2) + 2
  ) / 2.0;

  P1=PointMassique(
    Complexe(
        ((std::sqrt(2)/2.0) - (std::sqrt(3)/3.0))*(3+std::sqrt(3)),
        1 + (1+std::sqrt(3))*(1-std::sqrt(2))
    ),
    Complexe(w1,0)
  );

  P2=PointMassique(
    Complexe(2.0 , -std::sqrt(3)),
    Complexe(1.0, 0.0)
  );

  cout<<"//////////////////////////////////////////"<<endl;

  cout<<"Point :"<<endl;
  P0.afficher();
  P1.afficher();
  P2.afficher();
  cout<<"//////////////////////////////////////////"<<endl;

  cc.couleur.x = 1.0;
  cc.couleur.y = 0.0;
  cc.couleur.w = 0.0;
  cc.points.push_back(P0);
  cc.points.push_back(P1);
  cc.points.push_back(P2);
  courbesComplexe.push_back(cc);
  cc.points.clear();
  

}


void init()
{ 
  initCourbe(); //initialise les valeurs des points de contrôle des courbes
  initParamH(0);
  double xO=0.,yO=0.,xI=1.,yI=0.,xJ=0.,yJ=1.;
       

}   



void drawGUI()
{
    ImGui::Begin("Controle Courbe");
    ImGui::SetNextWindowSize(ImVec2(300, 400), ImGuiCond_Once);

    ImGui::Text("Parametre HC");


    ImGui::SliderInt("mode", &mode, 0, 3);

    if(ImGui::Button("Affiche debug"))
    {
      okTxt = !okTxt;
    }
    if(ImGui::Button("Reset Vue"))
    {
        Scal = 12;
        trX = 0;
        trY = 0;
        anglex = 0;
        angley = 0;
    }

    ImGui::End();
}





// fonction permettant d'afficher les objets en utilisant des listes   
void affichage()
{
  initParamH(mode);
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

    glRotatef(180,0.0,1.0,0.0);
    glRotatef(180,1.0,0.0,0.0);

    glTranslatef(-trX,trY,0.);

    // COURBES
    for (int i = 0; i < courbesComplexe.size(); i++)
    {
      if(okTxt)
      cout<<"//////////////////////////////"<<endl;
        traceBezierComplexe(i,courbesComplexe,parametreHC);

        traceBezierComplexe(i,courbesComplexe,parametreHC2);
    }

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

