#include "BestioleStd.h"

#include <utility>

BestioleStd::BestioleStd(int ageLimite, double vitesseCroisiere,
                         double taille, double probaMortCollision,
                         std::unique_ptr<Comportement> comportement)
    : Bestiole(ageLimite, vitesseCroisiere, taille, probaMortCollision, std::move(comportement))
{
}

std::unique_ptr<Bestiole> BestioleStd::clone() const
{
    // Copie independante des equipements et du comportement, avec une nouvelle identite.
    std::unique_ptr<BestioleStd> enfant(new BestioleStd(*this));
    enfant->devenirNouveauNe();   // age nul, vivante
    // La position copiee sera tiree a nouveau lors de l'insertion dans le milieu.
    return std::move(enfant);
}
