#ifndef _KAMIKAZE_H_
#define _KAMIKAZE_H_

#include <vector>
#include "Comportement.h"

// Se dirige vers le voisin percu le plus proche.
class Kamikaze : public Comportement
{
public :
   void agir( Bestiole & b,
              const std::vector<Bestiole*> & proches,
              Bestiole * plusProche ) override;

   const char *getNom() const override { return "Kamikaze"; }
   Comportement * clone() const override { return new Kamikaze( *this ); }
   Couleur getCouleur() const override { return Couleur{255, 0, 0 }; }
   TypeComportement getType() const override { return TypeComportement::KAMIKAZE; }

};

#endif
