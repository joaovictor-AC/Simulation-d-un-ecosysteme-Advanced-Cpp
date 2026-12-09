#ifndef _PEUREUSE_H_
#define _PEUREUSE_H_
#include "Comportement.h"

// Fuit le centre du groupe lorsque le nombre de voisins depasse le seuil.
class Peureuse : public Comportement
{
public:
   void agir(Bestiole &b, const std::vector<Bestiole *> &proches, Bestiole *plusProche) override;
   const char *getNom() const override { return "Peureuse"; }
   Comportement *clone() const override { return new Peureuse(*this); }
   Couleur getCouleur() const override { return Couleur{{0, 0, 220}}; }
   TypeComportement getType() const override { return TypeComportement::PEUREUSE; }

};
#endif
