#include "GUI.h"
#include "structures.h"
#include "initialisationSample.h"

#include "imgui/imgui.h"

void updateCourbeGUI()
{
    if (courbesComplexe.empty())
        return;

    if (courbeSelec < 0 ||
        courbeSelec >= (int)courbesComplexe.size())
        return;

    Courbe& courbe = courbesComplexe[courbeSelec];

    LstPoint = courbe.points;
    degre = (int)LstPoint.size() - 1;

    pX.resize(degre + 1);
    pY.resize(degre + 1);
    pWX.resize(degre + 1);
    pWY.resize(degre + 1);

    for (int i = 0; i <= degre; i++)
    {
        pX[i]  = LstPoint[i].getCP().getX();
        pY[i]  = LstPoint[i].getCP().getIY();
        pWX[i] = LstPoint[i].getCW().getX();
        pWY[i] = LstPoint[i].getCW().getIY();
    }
}


void cleanner(vector<Courbe> *courbesComplexe, int *nbCourbe){
  if (courbesComplexe->size() > (size_t)*nbCourbe)
    courbesComplexe->resize(*nbCourbe);
}
int selectM=0;
void drawGUI(
    int *mode,
    int *numCourbe,
    vector<PointMassique> *LstPoint,
    bool *PComplexe,
    int *degre,
    vector<double> *pX,
    vector<double> *pY,
    vector<double> *pWX,
    vector<double> *pWY,
    int *nbIter,
    bool *okTxt,
    bool *tracePCI,
    bool *tracePCQ,
    bool *tracerAvecPoint,
    int *methodeCalcul,
    double *dist,
    double *Scal,
    double *trX,
    double *trY,
    int *anglex,
    int *angley,
    int *courbeSelec,
    vector<Courbe> *courbesComplexe,
    int *nbCourbe,
    int *pointSelec,
    double *T,
    int *selectionAlgoPD,
    char *textePD
)
{
  ImGui::SetNextWindowSize(ImVec2(400, 800), ImGuiCond_Once);

  ImGui::Begin("Controle Courbe");
  ImGui::SetWindowFontScale(1.3f); // 1.0 = normal
  if (ImGui::SliderInt("ExportVisu/import", &selectM, 0, 1))
  {

  }
  if(selectM==0){
    ImGui::Text("NomFichierPD");

        ImGui::InputText(
            "##ecriture",
            textePD,
            256
        );

        ImGui::Text("Parametre HC");

        if (ImGui::SliderInt("mode", mode, 0, 4))
        {
            if (!courbesComplexe->empty() &&
                *courbeSelec >= 0 &&
                *courbeSelec < (int)courbesComplexe->size())
            {
                initParamH(*mode, (*courbesComplexe)[*courbeSelec]);

                
                compileCourbe();
        
                std::cout << "Mode changé : "
                          << *mode
                          << std::endl;
            }
        }

if (ImGui::SliderInt("SelectionCourbe", numCourbe, 0, 17))
     {
     cleanner(courbesComplexe, nbCourbe);
     initCourbe(*numCourbe, courbesComplexe);    
     *courbeSelec = 0;
     updateCourbeGUI();      // recharge LstPoint, pX, pY, pWX, pWY
     compileCourbe();
     glutPostRedisplay();
  }
  if (ImGui::SliderInt("Nombre D'iteration", nbIter, 0, 4))
  {
      compileCourbe();
  }
  if (ImGui::SliderInt("Degrée", degre, 1, 4))
  {
      compileCourbe();
  }

  if(ImGui::Button("Affiche debug")){
    *okTxt = !(*okTxt);
  }
  ImGui::SameLine();

  if(ImGui::Button("PCI")){
    *tracePCI = !(*tracePCI);
    compileCourbe();
  }
  ImGui::SameLine();

  if(ImGui::Button("PCQ")){
    *tracePCQ = !(*tracePCQ);
    compileCourbe();
  }
  ImGui::SameLine();

  if(ImGui::Button("tracerAvecPoint")){
    *tracerAvecPoint = !(*tracerAvecPoint);
    compileCourbe();
  }
  if (ImGui::SliderInt("Choix algo Point Dominants (pa implémenter pour le moment)", selectionAlgoPD, 0, 4))
  {
      compileCourbe();
  }
  
  if(ImGui::Button("AffichePointDominant")){
    AffichePointDominant = !(AffichePointDominant);
    compileCourbe();
  }

  const char* methodes[] = {
    "De Casteljau",
    "Bernstein",
    "De Casteljau + PH",
    "Bernstein + PH",
    "Subdivision"
};

if (ImGui::Combo(
  "Methode de calcul",
  methodeCalcul,
  methodes,
  IM_ARRAYSIZE(methodes)))
{
  compileCourbe();
}

  if(ImGui::CollapsingHeader("Vue")){

    if(ImGui::Button("+")){
      *dist = *dist + 2.5;
      *Scal = *Scal + 2.5;
      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("^")){
      *trY -= 0.25;  glutPostRedisplay();
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button("-")){
      *dist = *dist - 2.5;
      *Scal = *Scal - 2.5;
      glutPostRedisplay();
    }

    if(ImGui::Button("<")){
      *trX -= 0.25;  glutPostRedisplay();

      glutPostRedisplay();
    }

    ImGui::SameLine();
    if(ImGui::Button("V")){
      *trY += 0.25;  glutPostRedisplay();
      glutPostRedisplay();
    }
    ImGui::SameLine();
    if(ImGui::Button(">")){
      *trX += 0.25;  glutPostRedisplay();

      glutPostRedisplay();
    }

    if(ImGui::Button("Reset Vue")){
      *Scal = 12;
      *trX = 0;
      *trY = 0;
      *anglex = 0;
      *angley = 0;
      glutPostRedisplay();
    }

  }

  if (ImGui::CollapsingHeader("Point")) {

    if (ImGui::SliderInt("courbeSelec", courbeSelec, 0, courbesComplexe->size()-1))
    {
      *degre = (*courbesComplexe)[*courbeSelec].points.size()-1;
      LstPoint->clear();
      *LstPoint = (*courbesComplexe)[*courbeSelec].points;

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
      compileCourbe();
    }

    if(ImGui::Button("garde que les ajouts")){
      if (courbesComplexe->size() > (size_t)*nbCourbe) {
          courbesComplexe->resize(*nbCourbe);
      }
      compileCourbe();
    }
    if(ImGui::Button("Reset LStCourbe")){
      *nbCourbe = 0;
      courbesComplexe->clear();
      initCourbe(*numCourbe, courbesComplexe);
      //ajoutCourbe();
      compileCourbe();
      glutPostRedisplay();
    }

    if(ImGui::Button("supp")){

      if (!courbesComplexe->empty() && *courbeSelec >= 0 && *courbeSelec < (int)courbesComplexe->size()){
          courbesComplexe->erase(courbesComplexe->begin() + *courbeSelec);
          if(*courbeSelec < *nbCourbe){
            *nbCourbe -= 1;
          }
          compileCourbe();
          glutPostRedisplay();
      }
    }

    for (int i = 0; i <= *degre; i++) {

        ImGui::Separator();
        ImGui::Text("P%d", i);

        ImGui::PushID(i);

        bool changed = false;

        changed |= ImGui::InputDouble("X", &(*pX)[i], 0.01, 1.0, "%.4f");
        changed |= ImGui::InputDouble("Y", &(*pY)[i], 0.01, 1.0, "%.4f");

        changed |= ImGui::InputDouble("WX", &(*pWX)[i], 0.01, 1.0, "%.4f");
        changed |= ImGui::InputDouble("WY", &(*pWY)[i], 0.01, 1.0, "%.4f");

        if(ImGui::Button("Selectionner")){
          *pointSelec = i;
          compileCourbe();
          glutPostRedisplay();
        }

        ImGui::PopID();

        if (changed) {

          (*LstPoint)[i].setCP(
              Complexe((*pX)[i], (*pY)[i])
          );

          (*LstPoint)[i].setCW(
              Complexe((*pWX)[i], (*pWY)[i])
          );

          // recalcul uniquement du point automatique
          if (*numCourbe == 4) {
              *LstPoint = demiCercleDeg2(*LstPoint);

              // sync GUI avec P1 recalculé
              for(int j = 0; j <= *degre; j++) {
                  (*pX)[j]  = (*LstPoint)[j].getCP().getX();
                  (*pY)[j]  = (*LstPoint)[j].getCP().getIY();
                  (*pWX)[j] = (*LstPoint)[j].getCW().getX();
                  (*pWY)[j] = (*LstPoint)[j].getCW().getIY();
              }
          }

          glutPostRedisplay();
        }
    }

  }

  if (ImGui::CollapsingHeader("Inversion"))
  {
    if(ImGui::Button("inverser")){
      (*courbesComplexe)[*courbeSelec] = inverserCourbe((*courbesComplexe)[*courbeSelec], (*courbesComplexe)[*courbeSelec].inv);

          compileCourbe();
          glutPostRedisplay();
    }

    Courbe& courbe = (*courbesComplexe)[*courbeSelec];
          ImGui::Separator();
          ImGui::Text("Parametres inversion");

          // récupérer les valeurs actuelles
          double omegaX = courbe.inv.zOmega.getX();
          double omegaY = courbe.inv.zOmega.getIY();
          

          bool changedOmegaX = ImGui::InputDouble(
            "Omega X",
            &omegaX,
            0.01, 1.0, "%.4f"
          );
        
        bool changedOmegaY = ImGui::InputDouble(
            "Omega Y",
            &omegaY,
            0.01, 1.0, "%.4f"
          );
        
        if (changedOmegaX || changedOmegaY){
          courbe.inv.zOmega.setX(omegaX);
        }
        if (changedOmegaY){
          courbe.inv.zOmega.setIY(omegaY);
        }

          ImGui::InputDouble(
              "k",
              &courbe.inv.k,
              0.01, 1.0, "%.4f"
          );

  }
  if (ImGui::CollapsingHeader("cinématique"))
  {
      if (ImGui::InputDouble("T", T, 0.01, 1.0, "%.4f"))
      {
          if (*T > 1.0)
          {
              *T = 0.0;
              if (*courbeSelec < static_cast<int>(courbesComplexe->size()) - 1)
                  (*courbeSelec)++;
          }
          else if (*T < 0.0)
          {
              *T = 1.0;
              if (*courbeSelec > 0)
                  (*courbeSelec)--;
          }
          cout << "T = " << *T
     << "  courbeSelec = " << *courbeSelec << endl;
          compileCourbe();
          glutPostRedisplay();
      }
  }

  if(ImGui::Button("actualiser") && !courbesComplexe->empty()){
    initParamH(*mode, (*courbesComplexe)[*numCourbe]);
    actualiseCourbe();
    compileCourbe();
    glutPostRedisplay();
  }

  if(ImGui::Button("ajout")){
    initParamH(*mode, (*courbesComplexe)[*numCourbe]);    *nbCourbe += 1;
    ajouterCourbe(*LstPoint, *PComplexe, courbesComplexe);
    compileCourbe();
    glutPostRedisplay();
  }

  if(ImGui::Button("Quit")){
    exit(0);
  }
    ImGui::End();
}
else
{
    ImGui::Text("Écriture");

    static char texte[256] = "";

    ImGui::InputText(
        "##ecriture",
        texte,
        sizeof(texte)
    );

    if (ImGui::Button("Lancer"))
    {
        std::cout << "Texte écrit : " << texte << std::endl;
        loadData(texte,LstPoint, courbesComplexe);
        compileCourbe();
        glutPostRedisplay();
        // Ton traitement ici
    }

    ImGui::End();
}
}