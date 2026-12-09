#ifndef _FABRIQUE_BESTIOLES_H_
#define _FABRIQUE_BESTIOLES_H_

#include "Bestiole.h"
#include "ConfigurationAquarium.h"


// Factory Method : equipe l'individu et delegue sa creation a la fabrique concrete.
class FabriqueBestioles {
private:
    ConfigurationAquarium configuration;


protected:
    // Methode fabrique (factory method) : quelle espece de bestiole creer
    virtual std::unique_ptr<Bestiole> nouvelleBestiole(std::unique_ptr<Comportement> comportement) const = 0;

public:
    explicit FabriqueBestioles(const ConfigurationAquarium& config);
    virtual ~FabriqueBestioles() {}

    std::unique_ptr<Bestiole> creerBestiole(void) const;

    const ConfigurationAquarium & getConfiguration(void) const { return configuration; }
};
#endif
