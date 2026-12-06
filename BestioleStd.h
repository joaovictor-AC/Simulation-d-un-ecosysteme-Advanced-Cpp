#ifndef BESTIOLE_STD_H
#define BESTIOLE_STD_H

#include "Bestiole.h"

// Espece standard de bestiole (produit concret du pattern Factory Method).
// Elle reprend tout le comportement commun defini dans Bestiole ; elle ne
// definit que ce qui est propre a l'espece : comment elle se clone.
class BestioleStd : public Bestiole
{
public:
    BestioleStd(int ageLimite, double vitesseCroisiere,
                double taille, double probaMortCollision,
                std::unique_ptr<Comportement> comportement);

    // Un clone d'une BestioleStd est une BestioleStd
    std::unique_ptr<Bestiole> clone() const override;
};

#endif
