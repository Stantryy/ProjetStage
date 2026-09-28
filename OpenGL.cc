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
#include "Courbe.h"

#include "printInfo.h"
#include "traceBiblio.h"
#include "calculeCourbe.h"
#include "inversion.h"
#include "initialisationSample.h"  
#include "GUI.h"  
#include "exportData.h"
#include "Cornic.h"

/////////////////////:
#include "imgui/imgui.h"
#include "imgui/backends/imgui_impl_glut.h"
#include "imgui/backends/imgui_impl_opengl2.h"

bool imguiReady = false;
////////////////////
//complexe

vector<Courbe> courbesComplexe; // contiens les courbes à tracer
char textePD[256] = "";
vector<double> pX  ;
vector<double>  pY  ;
vector<double>  pWX ;
vector<double>  pWY ;
bool PComplexe=false;
bool tracePCQ=false;
bool tracePCI=true;
bool uneCourbe=false;
bool inversionOK=false;
bool AffichePointDominant=false;
int nbIter=0;
int pointSelec=0;
int courbeSelec=0;
int selectionAlgoPD=0;

int nbCourbe=0;
vector<PointMassique> LstPoint;
bool okTxt = false;
int numCourbe=0;
int degre = 2;

enum MethodeCalcul {
    CASTELJAU,
    BERNSTEIN,
    CASTELJAU_PH,
    BERNSTEIN_PH,
    SUBDIVISION
};

int methodeCalcul = CASTELJAU;

bool tracerAvecPoint = false;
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


void initParamH(int mode, Courbe& courbe)
{
    if (courbe.points.size() < 3)
        return;

    double w1 = courbe.points[1].getCW().getX();
    double w2 = courbe.points[2].getCW().getX();

    PH& parametreHC = courbe.parametreHC;

    if(mode == 0)
    {
      parametreHC.a = 0.0;
      parametreHC.b = 1.0;
      parametreHC.c = 1.0;
      parametreHC.d = 1.0;
    }
    else if(mode == 1)
    {
        parametreHC.a = 0.0;
        parametreHC.b = 0.5;
        parametreHC.c = 1.0;
        parametreHC.d = 1.0;
    }
    else if(mode == 2)
    {
        parametreHC.a = 0.5;
        parametreHC.b = 1.0;
        parametreHC.c = 1.0;
        parametreHC.d = 1.0;
    }
    else if(mode == 3)
    {
        parametreHC.a = 0.0;
        parametreHC.b = 1.0;
        parametreHC.c = 1.0;
        parametreHC.d = 1.0;
    }
    else
    {
      parametreHC.a =
      (1-w1+sqrt(w1*w1-w2))
      /
      (1-2*w1+w2);

  parametreHC.b =
      (1-w1-sqrt(w1*w1-w2))
      /
      (1-2*w1+w2);

  parametreHC.c = 1.0;
  parametreHC.d = 1.0;
    }

    std::cout
        << "PH mode " << mode
        << " : "
        << parametreHC.a << ", "
        << parametreHC.b << ", "
        << parametreHC.c << ", "
        << parametreHC.d
        << std::endl;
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
  courbesComplexe[courbeSelec].points.clear();
  for(int i=0;i<LstPoint.size();i++){
    LstPoint[i].afficher();
    courbesComplexe[courbeSelec].points.push_back(LstPoint[i]);

  }

}


void init()
{
    initCourbe(0, &courbesComplexe);

    if (!courbesComplexe.empty())
        initParamH(0, courbesComplexe[0]);

    compileCourbe();
}
GLuint courbeList = 3;


void compileCourbe() {
  if (courbesComplexe.empty()) return;
  if (courbeSelec < 0 || courbeSelec >= (int)courbesComplexe.size())
      courbeSelec = 0;
  
    double xO=0.,yO=0.,xI=1.,yI=0.,xJ=0.,yJ=1.;

    glNewList(1, GL_COMPILE_AND_EXECUTE);
        trace_segment(xO,yO,xI,yI, 1.0,0.0,1.0, 2.0);
        trace_segment(xO,yO,xJ,yJ, 0.2,0.2,0.0, 2.0);
    glEndList();


    glNewList(courbeList, GL_COMPILE);


    cout << "////////////////////////::" << endl;
    for(int i=0;i<courbesComplexe.size();i++){
        cout<<"Courbe "<<i<<" : "<<endl;
        for(int j=0;j<courbesComplexe[i].points.size();j++){
            cout<<"Point "<<j<<" "<<endl;
            courbesComplexe[i].points[j].afficher();
        }
    }


    for (int j = 0; j < courbesComplexe.size(); j++){



      switch (methodeCalcul){
        case CASTELJAU:
          cout << " -> CASTELJAU" << endl;
          traceAvecPoidComplexeCasteljau(
              courbesComplexe[j],
              j
          );

          break;


        case BERNSTEIN:
          cout << " -> BERNSTEIN" << endl;
            traceAvecPoidComplexeBernstein(
                courbesComplexe[j],
                j
            );

            break;


        case CASTELJAU_PH:
          cout << " -> CASTELJAU_PH" << endl;

            traceAvecPoidComplexePH(
                courbesComplexe[j],
                j
            );

            break;


        case BERNSTEIN_PH:
          cout << " -> BERNSTEIN_PH" << endl;

            traceAvecPoidComplexeBernsteinPH(
                courbesComplexe[j],
                j
            );

            break;


        case SUBDIVISION:
          cout << " -> SUBDIVISION" << endl;

            traceBezierHomogaphiqueLineaire(
                j,
                courbesComplexe[j],
                nbIter
            );

            break;
      }

      Couleur cool;
      cool.r=1.0,
      cool.g=0.0;
      cool.b=1.0;
      if(AffichePointDominant){
        calculPointsDominantsCornic(courbesComplexe[j], 1,110,j,textePD);
        //exportPointDoinant
        //exportPointDominant(courbesComplexe[j],"PD"+to_string(j));
      
      }
      tracePointsC(courbesComplexe[j],cool); //trace point de contôle
      string nom="Courbe "+to_string(j)+"_Initial";
      exportLatexCourbe(courbesComplexe[j],nom);

    }



    glEndList();

    glNewList(2, GL_COMPILE);
    cout << "compileCourbe : courbeSelec = " << courbeSelec << endl;
    cout << "Affichage courbe " << courbeSelec << endl;
    afficheT(T,courbeSelec,courbesComplexe[courbeSelec]);
    glEndList();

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
    glCallList(1);
    glCallList(2);

    glCallList(courbeList);
    //cout<<"test"<<endl;
    // ---------- IMGUI ----------

    ImGui_ImplOpenGL2_NewFrame();

    ImGui_ImplGLUT_NewFrame();

    ImGui::NewFrame();

    drawGUI(&mode, &numCourbe, &LstPoint, &PComplexe, &degre,
      &pX, &pY, &pWX, &pWY, &nbIter, &okTxt, &tracePCI,
      &tracePCQ, &tracerAvecPoint, &methodeCalcul,
      &dist, &Scal, &trX, &trY, &anglex, &angley,
      &courbeSelec, &courbesComplexe, &nbCourbe, &pointSelec,&T,&selectionAlgoPD,textePD);
    ImGui::Render();

    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());

    // ---------------------------

    glutSwapBuffers();
    glutPostRedisplay();
}

