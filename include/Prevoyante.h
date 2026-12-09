#ifndef _PREVOYANTE_H_
#define _PREVOYANTE_H_

#include <vector>
#include "Comportement.h"

// Anticipe les collisions en projetant les trajectoires a vitesse constante.
class Prevoyante : public Comportement
{
public :
   void agir( Bestiole & b,
              const std::vector<Bestiole*> & proches,
              Bestiole * plusProche ) override;

   const char *getNom() const override { return "Prevoyante"; }
   Comportement *clone() const override { return new Prevoyante(*this); }
   Couleur getCouleur() const override { return Couleur{255, 140, 0}; }
   TypeComportement getType() const override { return TypeComportement::PREVOYANTE; }

};

#endif
