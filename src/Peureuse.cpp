#include "Peureuse.h"
#include "Bestiole.h"
#include <cmath>

namespace {
constexpr int NB_MAX = 3;
constexpr double FACTEUR_FUITE = 3.;
}

void Peureuse::agir(Bestiole &b, const std::vector<Bestiole *> &proches, Bestiole *)
{
   if (static_cast<int>(proches.size()) <= NB_MAX)
   {
      b.setVitesse(b.getVitesseCroisiere());   // vitesse normale
      return;
   }
   // Au-dela du seuil, calcule le centre du groupe a fuir.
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
   b.setVitesse(b.getVitesseCroisiere() * FACTEUR_FUITE);
}
