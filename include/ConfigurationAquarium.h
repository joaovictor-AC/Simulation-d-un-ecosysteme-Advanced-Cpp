#ifndef CONFIGURATION_AQUARIUM_H
#define CONFIGURATION_AQUARIUM_H

#include "distributionComportement.h"

struct Intervalle {
    double min;
    double max;
};

struct ConfigurationAquarium {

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
    Intervalle gammaYeux = {0.5, 1.0};

    // Oreilles
    Intervalle distanceOreilles = {50.0, 250.0};
    Intervalle gammaOreilles = {0.5, 1.0};

    // Nageoires
    Intervalle nu = {1.0, 2.0};

    // Carapace
// Carapace
    Intervalle coeff_mort = {1.0, 5.0};
    Intervalle eta = {1.0, 5.0};

    // Camouflage
    Intervalle psi = {0.1, 0.9};
};

#endif