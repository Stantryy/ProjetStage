#include "structures.h"
#include "calculeCourbe.h"



void initCourbe(int numCourbe,
    vector<PointMassique> *LstPoint,
    bool *PComplexe,
    int *degre,
    vector<double> *pX,
    vector<double> *pY,
    vector<double> *pWX,
    vector<double> *pWY){

    LstPoint->clear();
    double w1 = std::sqrt(
      2*std::sqrt(3) + 4*std::sqrt(2) + 2
    ) / 2.0;
    *PComplexe=false;
    switch(numCourbe){
        case 0:
            cout << "Courbe 0" << endl;
           LstPoint->push_back(PointMassique(
            Complexe(1.0, 1.0),
            Complexe(0.0, 0.0)
          ));


          LstPoint->push_back(PointMassique(
              Complexe(0.0, 0.0),
              Complexe(1.0, 0.0)
            ));


            LstPoint->push_back(PointMassique(
              Complexe(1.0, -1.0),
              Complexe(0.0, 0.0)
            ));
            ajoutCourbe();

            break;
        case 1:
            cout << "Courbe 1" << endl;

            LstPoint->push_back(PointMassique(
              Complexe(2.0, 0.0),
              Complexe(1.0, 0.0)
            ));
            LstPoint->push_back(PointMassique(
              Complexe(2.0, 2.0),
              Complexe(-sqrt(2)/2, 0.0)
            ));
          
            LstPoint->push_back(PointMassique(
              Complexe(0.0, 2.0),
              Complexe(1.0, 0.0)
            ));
            ajoutCourbe();

            break;

        case 2:
            cout << "Courbe 2" << endl;
            LstPoint->push_back(PointMassique(
              Complexe(std::sqrt(2), 1.0),
              Complexe(1.0, 0.0)
            ));
            LstPoint->push_back(PointMassique(
              Complexe(
                  ((std::sqrt(2)/2.0) - (std::sqrt(3)/3.0))*(3+std::sqrt(3)),
                  1 + (1+std::sqrt(3))*(1-std::sqrt(2))
              ),
              Complexe(w1,0)
            ));
            LstPoint->push_back(PointMassique(
              Complexe(2.0 , -std::sqrt(3)),
              Complexe(1.0, 0.0)
            ));
            ajoutCourbe();

            break;

        case 3: { //demi cercle 
            cout << "Courbe 3" << endl;
            double p0X,p0Y,p2X,p2Y,midX,midY,dx,dy,nx,ny,p1X,p1Y;
            
            LstPoint->push_back(PointMassique(
              Complexe(-1.0, 0.0),
              Complexe(1.0, 0.0)
            ));

            LstPoint->push_back( PointMassique(
              Complexe(0.0, 0.0),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back(PointMassique(
              Complexe(1.0 , 0.0),
              Complexe(1.0, 0.0)
            ));

            p0X = (*LstPoint)[0].getCP().getX();
            p0Y = (*LstPoint)[0].getCP().getIY();
            
            p2X = (*LstPoint)[2].getCP().getX();
            p2Y = (*LstPoint)[2].getCP().getIY();
            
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

            (*LstPoint)[1].setCP( Complexe(p1X, p1Y));
            ajoutCourbe();

            break;
        }

        case 4: // demi cercle
            cout << "Courbe 4" << endl;
        
            LstPoint->clear();
        
            for(int i = 0; i <= 2; i++) {
                LstPoint->push_back(
                    PointMassique(
                        Complexe(0, 0),
                        Complexe(0,0)
                    )
                );
            }
        
            *LstPoint = demiCercleDeg2(*LstPoint);
            ajoutCourbe();

            break;

        case 5: 
            cout << "Courbe 5" << endl;

            
            LstPoint->push_back(PointMassique(
              Complexe(0.0, 0.0),
              Complexe(1.0, 0.0)
            ));

            LstPoint->push_back( PointMassique(
              Complexe(1.0/3.0, 0.0),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back(PointMassique(
              Complexe(0.0 , 0.0),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back(PointMassique(
              Complexe(0.0 , 1.0),
              Complexe(0.0, 0.0)
            ));
            ajoutCourbe();

            
            break; 

        case 6: //fig12
            cout << "Courbe 6" << endl;
            
            LstPoint->push_back(PointMassique(
              Complexe(0.0, 0.0),
              Complexe(1.0, 0.0)
            ));

            LstPoint->push_back( PointMassique(
              Complexe(2.0, 0.0),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back(PointMassique(
              Complexe(0.0 , 2.0),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back(PointMassique(
              Complexe(0.0 , 0.0),
              Complexe(1.0, 0.0)
            ));

            ajoutCourbe();

            break; 

        case 7: //fig13
            cout << "Courbe 7" << endl;

            LstPoint->push_back(PointMassique( //P0=P4
              Complexe(0.0 , 0.0),
              Complexe(1.0, 0.0)
            ));
            LstPoint->push_back(PointMassique( //P1
              Complexe(double(1.0/4.0),double(1.0/4.0)),
              Complexe(0.0, 0.0)
            ));

            LstPoint->push_back( PointMassique( //P2
              Complexe(0.0, 0.0),
              Complexe(0.0, 0.0)
            ));


            LstPoint->push_back(PointMassique( //P3
              Complexe(double(1.0/4.0),double(-1.0/4.0)),
              Complexe(0.0, 0.0)
            ));
            LstPoint->push_back(PointMassique( //P4=P0
              Complexe(0.0 , 0.0),
              Complexe(1.0, 0.0)
            ));
            ajoutCourbe();

            
            break; 

        case 8:
            *PComplexe=true;
            LstPoint->push_back(PointMassique(
              Complexe(2.0 , 0.0),
              Complexe(1.0, 0.0)
            ));
            LstPoint->push_back(PointMassique(
              Complexe(-2.0,0.0),
              Complexe(0.0, 1.0)
            ));
            break;
            ajoutCourbe();

            
        case 9:
            *PComplexe=true;
            LstPoint->push_back(
              PointMassique(
                  Complexe(1,0),
                  Complexe(1,0)
              )
            );
          
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(0,0)
                )
            );
            
            LstPoint->push_back(
                PointMassique(
                    Complexe(-1,0),
                    Complexe(0,1) // i
                )
            );
            ajoutCourbe();

            break;

        case 10:
            *PComplexe=true;
            LstPoint->push_back(
              PointMassique(
                  Complexe(0,2),
                  Complexe(0,0)
              )
            );
          
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(1,0)
                )
            );
            
            LstPoint->push_back(
                PointMassique(
                    Complexe(2,0),
                    Complexe(0,0) 
                )
            );
            ajoutCourbe();

            break;
            
        case 11:
            *PComplexe=true;
            LstPoint->push_back(
              PointMassique(
                  Complexe(-0.2,0),
                  Complexe(1,0)
              )
            );
          
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(0.1,0)
                )
            );
            
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0.2),
                    Complexe(1,0) 
                )
            );
            ajoutCourbe();
            LstPoint->clear();

            LstPoint->push_back(
              PointMassique(
                  Complexe(0,0.2),
                  Complexe(1,0) 
              )
          );
            LstPoint->push_back(
              PointMassique(
                  Complexe(0.15,0.25),
                  Complexe(0,0) 
              )
          );
            
            LstPoint->push_back(
              PointMassique(
                  Complexe(0,0),
                  Complexe(0,0)
              )
            );
          
            LstPoint->push_back(
                PointMassique(
                    Complexe(-0.15,0.25),
                    Complexe(0,0)
                )
            );
            
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0.2),
                    Complexe(1,0) 
                )
            );
            ajoutCourbe();
            LstPoint->clear();
            LstPoint->push_back(
              PointMassique(
                  Complexe(0,0.2),
                  Complexe(1,0)
              )
            );
          
            LstPoint->push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(0.1,0)
                )
            );
            
            LstPoint->push_back(
                PointMassique(
                    Complexe(0.2,0),
                    Complexe(1,0) 
                )
            );
            ajoutCourbe();


            break;
            case 12:
            cout << "Courbe 12" << endl;
           LstPoint->push_back(PointMassique(
            Complexe(-1.0, 0.0),
            Complexe(1.0, 0.0)
          ));


          LstPoint->push_back(PointMassique(
              Complexe(0.0, 1.0),
              Complexe(1.0, 0.0)
            ));


            LstPoint->push_back(PointMassique(
              Complexe(1.0, 0.0),
              Complexe(1.0, 0.0)
            ));
            ajoutCourbe();

            break;

            case 13: //l
              *PComplexe=true;
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(-0.1,0),  Complexe(1.0,1.0)));
              LstPoint->push_back(PointMassique(Complexe(0,0),     Complexe(0.0,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              ajoutCourbe();

              LstPoint->clear(); //boucle
              LstPoint->push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,2.0), Complexe(0.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajoutCourbe();

              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint->push_back(PointMassique(Complexe(0.1,0),   Complexe(1,0)));
              ajoutCourbe();

              break;

              case 14: //a
              *PComplexe=true;
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.5,0.6),     Complexe(-0.7071,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1.0,0.0)));
              ajoutCourbe();
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,0.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,0.0),     Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              ajoutCourbe();
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,0.0),     Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.3,0.0),   Complexe(1.0,0.0)));
              ajoutCourbe();


              break;

              case 15: //d
              *PComplexe=true;
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.5,0.6),     Complexe(-0.7071,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1.0,0.0)));
              ajoutCourbe();
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,0.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,0.0),     Complexe(0.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,2.1),  Complexe(1.0,0.0)));
              ajoutCourbe();
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0.0,2.1),  Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,0.0),     Complexe(10.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.3,0.1),   Complexe(10.0,-10.0)));
              ajoutCourbe();


              break;

              case 16: //f
              *PComplexe=true;
              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(-0.1,0),  Complexe(1,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              ajoutCourbe();

              LstPoint->clear(); //boucle
              LstPoint->push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,2.0), Complexe(0.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajoutCourbe();

              LstPoint->clear(); //boucle basse
              LstPoint->push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint->push_back(PointMassique(Complexe(0.5,-2.0), Complexe(0.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajoutCourbe();

              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              LstPoint->push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint->push_back(PointMassique(Complexe(0.1,0),   Complexe(1,0)));
              ajoutCourbe();

              break;

              case 17: //e
              *PComplexe=true;


              LstPoint->clear(); //boucle
              LstPoint->push_back(PointMassique(Complexe(0.0,0.2),   Complexe(0.0,2.0)));
              LstPoint->push_back(PointMassique(Complexe(0.0,0.6), Complexe(0.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0,0.2),   Complexe(2.0,0.0)));
              ajoutCourbe();

              LstPoint->clear();
              LstPoint->push_back(PointMassique(Complexe(0,0.2),   Complexe(1,0)));
              LstPoint->push_back(PointMassique(Complexe(0.05,-0.15),     Complexe(1.0,0.0)));
              LstPoint->push_back(PointMassique(Complexe(0.3,0.1),   Complexe(1,0)));
              ajoutCourbe();

              break;

        default:
            cout << "Courbe inconnu" << endl;
            break;
    }
    //cout<<"deg "<< degre <<endl;
  *degre = LstPoint->size()-1;
  pX->resize(*degre + 1);
  pY->resize(*degre + 1);
  pWX->resize(*degre + 1);
  pWY->resize(*degre + 1);
  
  for (int i = 0; i <= *degre; i++) {
      (*pX)[i]  = (*LstPoint)[i].getCP().getX();
      (*pY)[i]  = (*LstPoint)[i].getCP().getIY();
      (*pWX)[i] = (*LstPoint)[i].getCW().getX();
      (*pWY)[i] = (*LstPoint)[i].getCW().getIY();
  }

}