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
    // Copie profonde (constructeur de copie de Bestiole : nouvel identifiant)
    std::unique_ptr<BestioleStd> enfant(new BestioleStd(*this));
    enfant->devenirNouveauNe();   // age nul, vivante
    return std::move(enfant);
}
