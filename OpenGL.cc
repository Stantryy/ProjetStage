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
//#include <jpeglib.h>
//#include <jerror.h>
#define Pi 3.141592654
///////////////////////////////
#include <vector>
using namespace std;

////////////////////////////
#include "printInfo.h"
#include "traceBiblio.h"



///////////////////////////

bool changeMode=false; //activation ou non de changement de paramètre homographique
int mode=0; //numéro de preset du paramètre homographique choisie

PH paramH; //paramètre homographique
vector<courbe> courbes; // contiens les courbes à tracer
float valMaxDist=0.0; // valeur de la distace max entre  2 points dans une courbe
int courbeSelect=0; //numéro de la courbe séléctionner
int pointSelect=0; //point de la courbe Sélectionner
bool courbeChange= false; // activation ou non du changement de selection d'une courbe
//////////////////////////////////
float alpha1=1.0;
float alphaQ=-alpha1;

double Scal=36;
float T=0.0;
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

  printTest();
   glColor3f(0.0,0.0,0.0);
   //glEdgeFlag(GL_FALSE);
   glEdgeFlag(GL_TRUE);
  glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER,GL_TRUE);
 // glEnable(GL_LIGHTING);
  glDisable(GL_LIGHTING);


  /* enregistrement des fonctions de rappel */
  init();
  glutDisplayFunc(affichage);
  glutKeyboardFunc(clavier);
  glutReshapeFunc(reshape);
  glutMouseFunc(mouse);
  glutMotionFunc(mousemotion);


  /* Entree dans la boucle principale glut */
  glutMainLoop();
  return 0;
}


void initParamH(int mode){
  if(mode==0){
    paramH.a= alpha1;

    paramH.b=-1.0;
    paramH.c=1.0;
    paramH.d=0.0;
  }
  else if(mode==1){
    paramH.a= alpha1;
    paramH.b=1.0;
    paramH.c=1.0;
    paramH.d=0.0;
    
  }
  else{
    paramH.a= -alphaQ;
    paramH.b=alpha1;
    paramH.c=1.0;
    paramH.d=1.0;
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
  printMode(changeMode,indiceEnter,paramH.a,paramH.b,paramH.c,paramH.d);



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
      printMode(changeMode,mode,paramH.a,paramH.b,paramH.c,paramH.d);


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

    case 'a' : alpha1-=0.01;initParamH(mode);glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;
    case 'A' : alpha1+=0.01;initParamH(mode);glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;

    case 'z' : alphaQ-=0.01;initParamH(mode);glutPostRedisplay();cout<<"q :"<<alphaQ<<endl;break;
    case 'Z' : alphaQ+=0.01;initParamH(mode);glutPostRedisplay();cout<<"Q :"<<alphaQ<<endl;break;
    
  
    //Pour le point de la courbe séléctionner
    case 'x' : courbes[courbeSelect].points[pointSelect].x -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier coordonnées X
    case 'X' : courbes[courbeSelect].points[pointSelect].x += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; 

    case 'y' : courbes[courbeSelect].points[pointSelect].y -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier coordonnées Y
    case 'Y' : courbes[courbeSelect].points[pointSelect].y += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;


    case 'w' : courbes[courbeSelect].points[pointSelect].w -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break; //modifier poid w
    case 'W' : courbes[courbeSelect].points[pointSelect].w += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;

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


void initCourbe(){ // initialise les courbes 
 
courbe c;
 c.points.push_back({1.0, 1.0, 1.0});
 c.points.push_back({0.0, 0.0, 1.0});
 c.points.push_back({1.0, -1.0, 1.0});
 
 c.couleur.x=1.0;
 c.couleur.y=0.0;
 c.couleur.w=0.0;
 courbes.push_back(c);
  
/*
  courbe c;
 c.points.push_back({0.0, 0.0, 1.0});
 c.points.push_back({0.0, 1.0, 1.0});
 c.points.push_back({1.0, 1.0, 1.0});
 c.points.push_back({1.0, -1.0, 1.0});
 
 c.couleur.x=1.0;
 c.couleur.y=0.0;
 c.couleur.w=0.0;
 courbes.push_back(c);*/
 initParamH(0);
  afficheLstPcCourbes(courbes);

}


void init()
{ 
  initCourbe(); //initialise les valeurs des points de contrôle des courbes
  double xO=0.,yO=0.,xI=1.,yI=0.,xJ=0.,yJ=1.;
  glNewList(1,GL_COMPILE_AND_EXECUTE); //liste numero 1 compile une seul fois puis reste statique
    openGL(xI,yI,1.,0.,0.,10.); //I
    openGL(xJ,yJ,0.,0.5,0.,10.); //J
    openGL(xO,yO,0.,0.,1.,15.);//O
  glEndList();
  glNewList(2,GL_COMPILE_AND_EXECUTE);  //liste numero 2
    trace_segment(xO,yO,xI,yI,1.0,0.0,1.0,2.0); // on trace [OI]
    trace_segment(xO,yO,xJ,yJ,1.0,0.50,0.0,2.0);// on trace [OJ]
  glEndList();
  glNewList(3,GL_COMPILE_AND_EXECUTE);  //liste numero 3
  for (int i = 0; i < courbes.size(); i++)
    traceBezier(i,courbes);
  glEndList();
 
  glNewList(4,GL_COMPILE_AND_EXECUTE);  //liste numero 4
  for (int i = 0; i < courbes.size(); i++)
    traceBezierMassique(i,courbes);
  glEndList();
 
  glNewList(5,GL_COMPILE_AND_EXECUTE);  //liste numero 5
     
  glEndList();
  glNewList(6,GL_COMPILE_AND_EXECUTE); //liste numero 6
      
  glEndList();


cout<<"\n Voila, c'est fini"<<endl;

}   
// fonction permettant d'afficher les objets en utilisant des listes   
void affichage() 
{
  /* effacement de l'image avec la couleur de fond */
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();

  glTranslatef(0.0,0.0,dist);
  // Pour la 3D
 // glRotatef(-angley,1.0,0.0,0.0);
 //  glRotatef(-anglex,0.0,1.0,0.0);
 // Pour la 2D    
  glRotatef(-anglex+angley,0.0,0.0,1.0);
  glScalef(Scal,Scal,Scal); // diminution de la vue de la scene
  glRotatef(180,0.0,1.0,0.0);
  glRotatef(180,1.0,0.0,0.0);
  glTranslatef(-trX,trY,0.);


  //glCallList(1); // appel de la liste numero 1
  //glCallList(2);   // appel de la liste numero 2
  //glCallList(3);   // courbe bézier normal
  //glCallList(4);   // courbe bézier massique


  for (int i = 0; i < courbes.size(); i++) //trace toute les courbes
    traceBezierCPH(i,courbes,paramH.a,paramH.b,paramH.c,paramH.d); //avec la logique bézier massique avec changement de paramètre homographique
    //traceBezierMassique(i,courbes);
  afficheT(T,courbeSelect,courbes); 
 glFlush(); 
  // On echange les buffers
  glutSwapBuffers();
}

