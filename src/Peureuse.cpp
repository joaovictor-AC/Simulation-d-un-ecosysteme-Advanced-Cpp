// // Peureuse.cpp
// #include "Peureuse.h"
// #include "Bestiole.h"
// #include <cmath>

// void Peureuse::agir(
//     Bestiole &b,
//     const std::vector<Bestiole *> &proches,
//     Bestiole *)
// {
//    if (toursFuite > 0)
//    {
//       --toursFuite;

//       if (toursFuite == 0)
//          b.setVitesse(b.getVitesseCroisiere());

//       return;
//    }

//    if (static_cast<int>(proches.size()) > Bestiole::NB_MAX)
//    {
//       b.setOrientation(b.getOrientation() + M_PI);

//       b.setVitesse(
//           b.getVitesseCroisiere() * Bestiole::FACTEUR_FUITE);

//       toursFuite = Bestiole::DUREE_FUITE;
//    }
// }


// Peureuse.cpp
#include "Peureuse.h"
#include "Bestiole.h"
#include <cmath>

void Peureuse::agir(Bestiole &b, const std::vector<Bestiole *> &proches, Bestiole *)
{
   if (static_cast<int>(proches.size()) <= Bestiole::NB_MAX)
   {
      b.setVitesse(b.getVitesseCroisiere());   // vitesse normale
      return;
   }
   //Si nb bestioles détectées sup au seuil, fuite 
   // Barycentre des bestioles vues
   double cx = 0., cy = 0.;
   for (const Bestiole *o : proches)
   {
      cx += o->getX();
      cy += o->getY();
   }
   cx /= proches.size();
   cy /= proches.size();

   // Fuite : direction opposée au barycentre (axe y vers le bas, d'où le signe)
   b.setOrientation(std::atan2(cy - b.getY(), b.getX() - cx));
   b.setVitesse(b.getVitesseCroisiere() * Bestiole::FACTEUR_FUITE);
}