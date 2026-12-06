#ifndef _FABRIQUE_BESTIOLES_H_
#define _FABRIQUE_BESTIOLES_H_

#include "Bestiole.h"
#include "ConfigurationAquarium.h"


// Createur abstrait du pattern Factory Method.
// creerBestiole() fait la partie commune a toutes les especes (comportement
// selon la distribution, equipements) et delegue la creation de l'objet
// a la methode fabrique nouvelleBestiole(), redefinie par chaque fabrique concrete.
class FabriqueBestioles {
private:
    ConfigurationAquarium configuration;

    static const double PROBA_ACCESSOIRES;
    static const double PROBA_CAPTEURS;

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