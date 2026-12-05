// PersoMultiples.h
#ifndef _PersoMultiples_H_
#define _PersoMultiples_H_

#include <vector>
#include <memory>
#include "Comportement.h"

class PersoMultiples : public Comportement {
private:
   std::unique_ptr<Comportement> courant; //pas de risque de mmemory
   int compteur;
   double vitesseNormale;
   bool init;
   void changer(Bestiole &b);

public:
   PersoMultiples();
   PersoMultiples( const PersoMultiples & p );
   ~PersoMultiples() override = default;
   PersoMultiples &operator=(const PersoMultiples &) = delete;

   void agir(Bestiole &b,
             const std::vector<Bestiole *> &proches,
             Bestiole *plusProche) override;

   const char *getNom() const override { return "PersoMultiples"; }
   Comportement *clone() const override { return new PersoMultiples(*this); }
   Couleur getCouleur() const override { return Couleur{150, 0, 200}; }
   TypeComportement getType() const override { return TypeComportement::MULTIPLE; }

};

#endif