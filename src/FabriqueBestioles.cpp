
#include "FabriqueBestioles.h"
#include "FabriqueComportements.h"
#include "Aleatoire.h"
#include "distributionComportement.h"



FabriqueBestioles::FabriqueBestioles(
    const ConfigurationAquarium& config
)
    : configuration(config)
{ configuration.valider(); }

std::unique_ptr<Bestiole> FabriqueBestioles::creerBestiole(void) const
{
    // Tirage pondere selon les pourcentages configures.
    double r = Aleatoire::reel(0., 100.);
    TypeComportement type = configuration.distribution.back().type;

    for (const ConfigComportement& c : configuration.distribution) {
        if (r < c.probabilite) {
            type = c.type;
            break;
        }
        r -= c.probabilite;
    }

    // La fabrique concrete determine l'espece.
    std::unique_ptr<Bestiole> b = nouvelleBestiole(FabriqueComportements::creer(type));

    // Tirages independants : plusieurs equipements peuvent coexister.

    // Yeux
    if (Aleatoire::evenement(configuration.probaCapteurs)) {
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
    if (Aleatoire::evenement(configuration.probaCapteurs)) {
        b->equiperOreilles(
            Aleatoire::reel(configuration.distanceOreilles.min,
                            configuration.distanceOreilles.max),
            Aleatoire::reel(configuration.gammaOreilles.min,
                            configuration.gammaOreilles.max)
        );
    }

    // Nageoires
    if (Aleatoire::evenement(configuration.probaAccessoires)) {
        b->equiperNageoires(
            Aleatoire::reel(configuration.nu.min,
                            configuration.nu.max)
        );
    }

    // Carapace
    if (Aleatoire::evenement(configuration.probaAccessoires)) {
        b->equiperCarapace(
            Aleatoire::reel(configuration.coeff_mort.min,
                            configuration.coeff_mort.max),
            Aleatoire::reel(configuration.eta.min,
                            configuration.eta.max)
        );
    }

    // Camouflage
    if (Aleatoire::evenement(configuration.probaAccessoires)) {
        b->equiperCamouflage(
            Aleatoire::reel(configuration.psi.min,
                            configuration.psi.max)
        );
    }

    return b;
}
