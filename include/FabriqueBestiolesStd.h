#ifndef _FABRIQUE_BESTIOLES_STD_H_
#define _FABRIQUE_BESTIOLES_STD_H_

#include "FabriqueBestioles.h"

// Fabrique concrete de l'espece BestioleStd.
class FabriqueBestiolesStd : public FabriqueBestioles
{
protected:
    std::unique_ptr<Bestiole> nouvelleBestiole(std::unique_ptr<Comportement> comportement) const override;

public:
    explicit FabriqueBestiolesStd(const ConfigurationAquarium& config) : FabriqueBestioles(config) {}
};

#endif
