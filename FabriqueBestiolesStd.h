#ifndef _FABRIQUE_BESTIOLES_STD_H_
#define _FABRIQUE_BESTIOLES_STD_H_

#include "FabriqueBestioles.h"

// Createur concret du pattern Factory Method : fabrique des BestioleStd.
// Pour une nouvelle espece : une sous-classe de Bestiole
// + une sous-classe de FabriqueBestioles qui redefinit nouvelleBestiole().
class FabriqueBestiolesStd : public FabriqueBestioles
{
protected:
    std::unique_ptr<Bestiole> nouvelleBestiole(std::unique_ptr<Comportement> comportement) const override;

public:
    explicit FabriqueBestiolesStd(const ConfigurationAquarium& config) : FabriqueBestioles(config) {}
};

#endif
