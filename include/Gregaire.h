#ifndef _GREGAIRE_H_
#define _GREGAIRE_H_

#include <vector>
#include "Comportement.h"

// S'aligne sur la direction moyenne des voisins percus.
class Gregaire : public Comportement
{
public :
   void agir( Bestiole & b,
              const std::vector<Bestiole*> & proches,
              Bestiole * plusProche ) override;

   const char *getNom() const override { return "Gregaire"; }
   Comportement *clone() const override { return new Gregaire(*this); }
   Couleur getCouleur() const override { return Couleur{0, 160, 0}; }
   TypeComportement getType() const override { return TypeComportement::GREGAIRE; }
};

#endif
