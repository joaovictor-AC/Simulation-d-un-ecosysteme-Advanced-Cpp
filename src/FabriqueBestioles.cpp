
#include "FabriqueBestioles.h"
#include "FabriqueComportements.h"
#include "Aleatoire.h"
#include "distributionComportement.h"

const double FabriqueBestioles::PROBA_ACCESSOIRES = 0.5;
const double FabriqueBestioles::PROBA_CAPTEURS = 0.5;


FabriqueBestioles::FabriqueBestioles(
    const ConfigurationAquarium& config
)
    : configuration(config)
{}

std::unique_ptr<Bestiole> FabriqueBestioles::creerBestiole(void) const
{
    // 1. Tirage pondéré du comportement selon la distribution choisie
    // par l'utilisateur
    double r = Aleatoire::reel(0., 100.);
    TypeComportement type = configuration.distribution.back().type;

    for (const ConfigComportement& c : configuration.distribution) {
        if (r < c.probabilite) {
            type = c.type;
            break;
        }
        r -= c.probabilite;
    }

    // 2. Création de la bestiole avec son comportement :
    // déléguée à la méthode fabrique (l'espèce dépend de la fabrique concrète)
    std::unique_ptr<Bestiole> b = nouvelleBestiole(FabriqueComportements::creer(type));

    // 3. Attribution des équipements selon la configuration

    // Yeux
    if (Aleatoire::evenement(PROBA_CAPTEURS)) {
        b->equiperYeux(
            Aleatoire::reel(configuration.distanceYeux.min,
                            configuration.distanceYeux.max),
            Aleatoire::reel(configuration.angleYeux.min,
                            configuration.angleYeux.max),
            Aleatoire::reel(configuration.gammaYeux.min,
                            configuration.gammaYeux.max)
        );
    }

    // Oreilles
    if (Aleatoire::evenement(PROBA_CAPTEURS)) {
        b->equiperOreilles(
            Aleatoire::reel(configuration.distanceOreilles.min,
                            configuration.distanceOreilles.max),
            Aleatoire::reel(configuration.gammaOreilles.min,
                            configuration.gammaOreilles.max)
        );
    }

    // Nageoires
    if (Aleatoire::evenement(PROBA_ACCESSOIRES)) {
        b->equiperNageoires(
            Aleatoire::reel(configuration.nu.min,
                            configuration.nu.max)
        );
    }

    // Carapace
    if (Aleatoire::evenement(PROBA_ACCESSOIRES)) {
        b->equiperCarapace(
            Aleatoire::reel(configuration.coeff_mort.min,
                            configuration.coeff_mort.max),
            Aleatoire::reel(configuration.eta.min,
                            configuration.eta.max)
        );
    }

    // Camouflage
    if (Aleatoire::evenement(PROBA_ACCESSOIRES)) {
        b->equiperCamouflage(
            Aleatoire::reel(configuration.psi.min,
                            configuration.psi.max)
        );
    }

    return b;
}
