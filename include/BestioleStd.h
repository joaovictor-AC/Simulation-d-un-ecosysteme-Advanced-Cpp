#ifndef BESTIOLE_STD_H
#define BESTIOLE_STD_H

#include "Bestiole.h"

// Espece concrete : reutilise Bestiole et definit son clonage.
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
