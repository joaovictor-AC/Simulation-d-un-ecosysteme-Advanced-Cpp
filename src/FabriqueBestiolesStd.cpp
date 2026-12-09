#include "FabriqueBestiolesStd.h"

#include "BestioleStd.h"
#include "Aleatoire.h"

#include <utility>

// Tire les caracteristiques de l'espece dans les intervalles configures.
std::unique_ptr<Bestiole> FabriqueBestiolesStd::nouvelleBestiole(std::unique_ptr<Comportement> comportement) const
{
    const ConfigurationAquarium& c = getConfiguration();

    return std::unique_ptr<Bestiole>(new BestioleStd(
        Aleatoire::entier(static_cast<int>(c.ageLimite.min), static_cast<int>(c.ageLimite.max)),
        Aleatoire::reel(c.vitesseCroisiere.min, c.vitesseCroisiere.max),
        Aleatoire::reel(c.taille.min, c.taille.max),
        Aleatoire::reel(c.probaMortCollision.min, c.probaMortCollision.max),
        std::move(comportement)));
}
