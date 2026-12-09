#ifndef _COMPORTEMENT_H_
#define _COMPORTEMENT_H_

#include <vector>
#include "Couleur.h"
#include "distributionComportement.h"

class Bestiole;                      // déclaration anticipée

// Strategie de mouvement interchangeable, appliquee aux voisins percus.
class Comportement
{
public :
   virtual ~Comportement() {}

   virtual void agir( Bestiole & b,
                      const std::vector<Bestiole*> & proches,
                      Bestiole * plusProche ) = 0;

   virtual TypeComportement getType() const = 0;
   virtual const char *getNom() const = 0;

   virtual Comportement *clone() const = 0; // Copie possedee par l'appelant.
   virtual Couleur getCouleur() const = 0; // même type que dans les sous-classes
};

#endif
