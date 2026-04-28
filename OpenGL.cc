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

bool changeMode=false;
int mode=0;

PC paramH;
vector<courbe> courbes;
float valMaxDist=0.0;
int courbeSelect=0;
int pointSelect=0;
bool courbeChange= false;
//////////////////////////////////
float alpha1=0.0;
double Scal=36;
float T=0.1;
int courbeAparcourir=0;
double trX=0.0,trY=0.0,dist=0.;//,trZ=0.0
char presse;
int anglex,angley,x,y,xold,yold;

/* Prototype des fonctions */
void affichage();//  procedure a modifier en fonction de la scene
void clavier(unsigned char touche,int x,int y); 
void reshape(int x,int y);
void idle();
void mouse(int bouton,int etat,int x,int y);
void mousemotion(int x,int y);

//-************************************************************
//
//  Procedure avec mise en file des sommets des primitives
//
//-***********************************************************
void init();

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
    paramH.x=-1.0;
    paramH.y=1.0;
    paramH.w=0.0;
  }
  else if(mode==1){
    
      paramH.x=1.0;
      paramH.y=1.0;
      paramH.w=0.0;
    
  }
  else{
    paramH.x=-1.0;
    paramH.y=1.0;
    paramH.w=0.0;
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
  printMode(changeMode,indiceEnter,alpha1,paramH.x,paramH.y,paramH.w);



}



void clavier(unsigned char touche,int x,int y)
{
  switch (touche)
    {
    case 'c' :
      if(courbeChange==false){
        courbeChange=true;
        changeMode=false;
      }
      else{
        courbeChange=false;
      }
      printselectionEtat(courbeChange,courbeSelect,pointSelect);
      break;
    case 'm' :
      if(changeMode==false){
        changeMode=true;
        courbeChange=false;
      }
      else{
        changeMode=false;
      }
      printMode(changeMode,mode,alpha1,paramH.x,paramH.y,paramH.w);

      break;
    case 'q' : /*la touche 'q' permet de quitter le programme */
        exit(0);
    case '+' :
      dist+=0.5;
      Scal=Scal+0.5;
      glutPostRedisplay();
      break;
    case '-' :
      dist-=0.5;
      Scal=Scal-0.5;
      glutPostRedisplay();
      break;
    case 'e' : trX+=0.25;  glutPostRedisplay();  break;
    case 's' : trX-=0.25;  glutPostRedisplay();  break;
    case 'd' : trY-=0.25;  glutPostRedisplay();  break;
    case 'f' : trY+=0.25;  glutPostRedisplay();  break;

    case 't' : T-=0.01;glutPostRedisplay();cout<<"t :"<<T<<endl;break;
    case 'T' : T+=0.01;glutPostRedisplay();cout<<"t :"<<T<<endl;break;

    case 'a' : alpha1-=0.01;glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;
    case 'A' : alpha1+=0.01;glutPostRedisplay();cout<<"a :"<<alpha1<<endl;break;

    case 'x' : courbes[courbeSelect].points[pointSelect].x -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;
    case 'X' : courbes[courbeSelect].points[pointSelect].x += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;

    case 'y' : courbes[courbeSelect].points[pointSelect].y -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;
    case 'Y' : courbes[courbeSelect].points[pointSelect].y += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;


    case 'w' : courbes[courbeSelect].points[pointSelect].w -= 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;
    case 'W' : courbes[courbeSelect].points[pointSelect].w += 0.01;afficheValPoint(courbeSelect, pointSelect,courbes);break;

    case '0' : changementCoubeGlobal(0);break;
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


//fonction ou les objets sont a definir
void initCourbe(){
  /*
  float P0X=sqrt(2);
 float P1X=((sqrt(2)/2)-(sqrt(3)/3))*(3+sqrt(3));
 float P1Y=1+(1+sqrt(3))*(1-sqrt(2));
 float P2Y=-sqrt(3);
 courbe c;
 c.points.push_back({P0X, 1.0, 1.0});
 c.points.push_back({P1X, P1Y, 5.0});
 c.points.push_back({2.0, P2Y, 1.0});
 
 c.couleur.x=1.0;
 c.couleur.y=0.0;
 c.couleur.w=0.0;
 courbes.push_back(c);
*/
courbe c;
 c.points.push_back({1.0, 1.0, 1.0});
 c.points.push_back({0.0, 0.0, 1.0});
 c.points.push_back({1.0, -1.0, 1.0});
 
 c.couleur.x=1.0;
 c.couleur.y=0.0;
 c.couleur.w=0.0;
 courbes.push_back(c);
  
 initParamH(0);
  afficheLstPcCourbes(courbes);

}


void init()
{ 
  initCourbe();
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


  for (int i = 0; i < courbes.size(); i++)
    traceBezierCPH(i,courbes,alpha1,paramH.x,paramH.y,paramH.w);
    //traceBezierMassique(i,courbes);
  afficheT(T,courbeAparcourir,courbes); 
 glFlush(); 
  // On echange les buffers
  glutSwapBuffers();
}

