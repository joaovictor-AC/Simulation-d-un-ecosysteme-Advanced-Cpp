#ifndef _FABRIQUE_BESTIOLES_H_
#define _FABRIQUE_BESTIOLES_H_

#include "Bestiole.h"
#include "ConfigurationAquarium.h"


class FabriqueBestioles {
private:
    ConfigurationAquarium configuration;

    static const double PROBA_EQUIPEMENT;

public:
    explicit FabriqueBestioles(const ConfigurationAquarium& config);

    Bestiole creerBestiole(void) const;
};
#endif