#include "FabriqueBestiolesStd.h"

#include "BestioleStd.h"
#include "Aleatoire.h"

#include <utility>

// Caracteristiques de base de l'espece standard, tirees dans les intervalles
// de la configuration : age limite, vitesse de croisiere, taille, proba de mort en collision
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
