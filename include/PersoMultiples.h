#ifndef _PersoMultiples_H_
#define _PersoMultiples_H_

#include <memory>
#include <vector>
#include "Comportement.h"

// Delegue a une strategie simple, remplacee apres une duree aleatoire.
class PersoMultiples : public Comportement
{
private:
   std::unique_ptr<Comportement> courant;
   int compteur;
   double vitesseNormale;
   bool init;
   void changer(Bestiole& b);

public :
   PersoMultiples();
   PersoMultiples(const PersoMultiples& autre);
   PersoMultiples& operator=(const PersoMultiples&) = delete;

   void agir( Bestiole & b,
              const std::vector<Bestiole*> & proches,
              Bestiole * plusProche ) override;

   const char *getNom() const override { return "PersoMultiples"; }
   Comportement *clone() const override { return new PersoMultiples(*this); }
   Couleur getCouleur() const override { return Couleur{150, 0, 200}; }
   TypeComportement getType() const override { return TypeComportement::MULTIPLE; }

};

#endif
