#include "structures.h"
#include "calculeCourbe.h"
#include "initialisationSample.h"
#include "GUI.h"
void ajouterCourbe(std::vector<PointMassique>& LstPoint, bool PComplexe,std::vector<Courbe>* courbesComplexe){
  Courbe cc;
  Inversion inv;
  inv.zOmega = Complexe(0,0);
  inv.k = 2.0;
  cc.points = LstPoint;
  cc.isComplexe = PComplexe;
  cc.inv = inv;

  courbesComplexe->push_back(cc);

  LstPoint.clear();
}


void initCourbe(int numCourbe, std::vector<Courbe>* courbesComplexe)
{
    std::vector<PointMassique> LstPoint;
    bool PComplexe = false;

    auto ajouter = [&]()
    {
        ajouterCourbe(LstPoint, PComplexe, courbesComplexe);
    };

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
            ajouter();
updateCourbeGUI();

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
            ajouter();
updateCourbeGUI();

            break;

        case 2:


            break;

        case 3: { //demi cercle 
            cout << "Courbe 3" << endl;
            

            break;
        }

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
        
            ajouter();
updateCourbeGUI();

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
            ajouter();
updateCourbeGUI();

            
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

            ajouter();
updateCourbeGUI();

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
            ajouter();
updateCourbeGUI();

            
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
            ajouter();
updateCourbeGUI();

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
            ajouter();
updateCourbeGUI();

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
            ajouter();
updateCourbeGUI();

            break;
            
        case 11:
            PComplexe=true;
            LstPoint.push_back(
              PointMassique(
                  Complexe(-0.2,0),
                  Complexe(1,0)
              )
            );
          
            LstPoint.push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(0.1,0)
                )
            );
            
            LstPoint.push_back(
                PointMassique(
                    Complexe(0,0.2),
                    Complexe(1,0) 
                )
            );
            ajouter();
updateCourbeGUI();
            LstPoint.clear();

            LstPoint.push_back(
              PointMassique(
                  Complexe(0,0.2),
                  Complexe(1,0) 
              )
          );
            LstPoint.push_back(
              PointMassique(
                  Complexe(0.15,0.25),
                  Complexe(0,0) 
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
                    Complexe(-0.15,0.25),
                    Complexe(0,0)
                )
            );
            
            LstPoint.push_back(
                PointMassique(
                    Complexe(0,0.2),
                    Complexe(1,0) 
                )
            );
            ajouter();
updateCourbeGUI();
            LstPoint.clear();
            LstPoint.push_back(
              PointMassique(
                  Complexe(0,0.2),
                  Complexe(1,0)
              )
            );
          
            LstPoint.push_back(
                PointMassique(
                    Complexe(0,0),
                    Complexe(0.1,0)
                )
            );
            
            LstPoint.push_back(
                PointMassique(
                    Complexe(0.2,0),
                    Complexe(1,0) 
                )
            );
            ajouter();
updateCourbeGUI();


            break;
            case 12:
            cout << "Courbe 12" << endl;
           LstPoint.push_back(PointMassique(
            Complexe(-1.0, 0.0),
            Complexe(1.0, 0.0)
          ));


          LstPoint.push_back(PointMassique(
              Complexe(0.0, 1.0),
              Complexe(1.0, 0.0)
            ));


            LstPoint.push_back(PointMassique(
              Complexe(1.0, 0.0),
              Complexe(1.0, 0.0)
            ));
            ajouter();
updateCourbeGUI();

            break;

            case 13: //l
              PComplexe=true;
              LstPoint.clear();

              LstPoint.push_back(PointMassique(Complexe(-0.1,0),  Complexe(1.0,1.0)));
              LstPoint.push_back(PointMassique(Complexe(0,0),     Complexe(0.0,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear(); //boucle
              LstPoint.push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,2.0), Complexe(0.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint.push_back(PointMassique(Complexe(0.1,0),   Complexe(1,0)));
              ajouter();
updateCourbeGUI();

              break;

              case 14: //a
              PComplexe=true;
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.5,0.6),     Complexe(-0.7071,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1.0,0.0)));
              ajouter();
updateCourbeGUI();
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,0.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,0.0),     Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              ajouter();
updateCourbeGUI();
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,0.0),     Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.3,0.0),   Complexe(1.0,0.0)));
              ajouter();
updateCourbeGUI();


              break;

              case 15: //d
              PComplexe=true;
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,1.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.5,0.6),     Complexe(-0.7071,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1.0,0.0)));
              ajouter();
updateCourbeGUI();
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,0.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,0.0),     Complexe(0.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,2.1),  Complexe(1.0,0.0)));
              ajouter();
updateCourbeGUI();
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0.0,2.1),  Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,0.0),     Complexe(10.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.3,0.1),   Complexe(10.0,-10.0)));
              ajouter();
updateCourbeGUI();


              break;

              case 16: //f
              PComplexe=true;
              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(-0.1,0),  Complexe(1,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear(); //boucle
              LstPoint.push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,2.0), Complexe(0.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear(); //boucle basse
              LstPoint.push_back(PointMassique(Complexe(0.0,0.1),   Complexe(3.0,1.0)));
              LstPoint.push_back(PointMassique(Complexe(0.5,-2.0), Complexe(0.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1.5,0.0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0,0.1),   Complexe(1,0)));
              LstPoint.push_back(PointMassique(Complexe(0,0),     Complexe(0.1,0)));
              LstPoint.push_back(PointMassique(Complexe(0.1,0),   Complexe(1,0)));
              ajouter();
updateCourbeGUI();

              break;

              case 17: //e
              PComplexe=true;


              LstPoint.clear(); //boucle
              LstPoint.push_back(PointMassique(Complexe(0.0,0.2),   Complexe(0.0,2.0)));
              LstPoint.push_back(PointMassique(Complexe(0.0,0.6), Complexe(0.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0,0.2),   Complexe(2.0,0.0)));
              ajouter();
updateCourbeGUI();

              LstPoint.clear();
              LstPoint.push_back(PointMassique(Complexe(0,0.2),   Complexe(1,0)));
              LstPoint.push_back(PointMassique(Complexe(0.05,-0.15),     Complexe(1.0,0.0)));
              LstPoint.push_back(PointMassique(Complexe(0.3,0.1),   Complexe(1,0)));
              ajouter();
updateCourbeGUI();

              break;

        default:
            cout << "Courbe inconnu" << endl;
            break;
    }

    if (!courbesComplexe->empty())
{
    Courbe& courbe = courbesComplexe->back();

    LstPoint = courbe.points;
    PComplexe = courbe.isComplexe;
}


}