#ifndef CONFIGURATION_AQUARIUM_H
#define CONFIGURATION_AQUARIUM_H

#include <iosfwd>
#include "distributionComportement.h"

struct Intervalle {
    double min;
    double max;
};

// Parametres partages par la fabrique et sauvegardes avec les resultats.
struct ConfigurationAquarium {

    Intervalle ageLimite          = {1000, 2000};
    Intervalle vitesseCroisiere   = {1.0, 4.0};
    Intervalle taille             = {10.0, 30.0};   // taille fixe si min == max
    Intervalle probaMortCollision = {0.05, 0.30};

    double TAUX_NAISSANCE = 0.02f;   // Un tirage par pas pour tout le milieu.
    double TAUX_CLONAGE   = 0.0003f; // Un tirage par individu survivant et par pas.

    double probaCapteurs = 0.5, probaAccessoires = 0.5;
    unsigned int graine = 1;
    int largeur = 1280, hauteur = 800, population = 20;

    void lire(std::istream &);
    void ecrire(std::ostream &) const;
    void valider() const;

    // Probabilités des comportements définies par l'utilisateur
    DistributionComportement distribution = {
        {TypeComportement::GREGAIRE, 20.0},
        {TypeComportement::PEUREUSE, 20.0},
        {TypeComportement::KAMIKAZE, 20.0},
        {TypeComportement::PREVOYANTE, 20.0},
        {TypeComportement::MULTIPLE, 20.0}
    };

    // Yeux
    Intervalle angleYeux = {0.5236, 2.0944};
    Intervalle distanceYeux = {50.0, 200.0};
    Intervalle gammaYeux = {0.5, 1.0}; //capacité de détection

    // Oreilles
    Intervalle distanceOreilles = {50.0, 250.0};
    Intervalle gammaOreilles = {0.5, 1.0}; //capacité de détection

    // Nageoires
    Intervalle nu = {1.0, 2.0}; //coeff multiplicateur de vitesse

    // Carapace
    Intervalle coeff_mort = {1.0, 5.0}; //coeff de réduction de mort lors d'une collision
    Intervalle eta = {1.0, 5.0}; //coeff de réduction de vitesse

    // Camouflage
    Intervalle psi = {0.1, 0.9}; //capacité de camouflage
};

#endif
