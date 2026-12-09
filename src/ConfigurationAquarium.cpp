#include "ConfigurationAquarium.h"
#include <algorithm>
#include <cmath>
#include <climits>
#include <iomanip>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
struct Plage {
    const char *nom;
    Intervalle ConfigurationAquarium::*champ; // Designe un champ, pas une instance de configuration.
    double minimum, maximum;
};
const double positif = std::numeric_limits<double>::min();
const double libre = std::numeric_limits<double>::max();
// Meme table pour valider, lire et ecrire les intervalles.
const Plage plages[] = {
    {"ageLimite", &ConfigurationAquarium::ageLimite, 1, INT_MAX},
    {"vitesseCroisiere", &ConfigurationAquarium::vitesseCroisiere, 0, libre},
    {"taille", &ConfigurationAquarium::taille, positif, libre},
    {"probaMortCollision", &ConfigurationAquarium::probaMortCollision, 0, 1},
    {"angleYeux", &ConfigurationAquarium::angleYeux, positif, 2 * std::acos(-1.)},
    {"distanceYeux", &ConfigurationAquarium::distanceYeux, positif, libre},
    {"gammaYeux", &ConfigurationAquarium::gammaYeux, 0, 1},
    {"distanceOreilles", &ConfigurationAquarium::distanceOreilles, positif, libre},
    {"gammaOreilles", &ConfigurationAquarium::gammaOreilles, 0, 1},
    {"nu", &ConfigurationAquarium::nu, 1, libre},
    {"coeff_mort", &ConfigurationAquarium::coeff_mort, 1, libre},
    {"eta", &ConfigurationAquarium::eta, 1, libre},
    {"psi", &ConfigurationAquarium::psi, 0, 1}
};
}

void ConfigurationAquarium::valider() const
{
    for (const auto &p : plages) {
        const auto &v = this->*p.champ;
        // Cette forme rejette aussi NaN, dont les comparaisons sont fausses.
        if (!(p.minimum <= v.min && v.min <= v.max && v.max <= p.maximum))
            throw std::invalid_argument(std::string("Intervalle invalide : ") + p.nom);
    }
    if (std::floor(ageLimite.min) != ageLimite.min || std::floor(ageLimite.max) != ageLimite.max)
        throw std::invalid_argument("Les ages doivent etre entiers");
    for (double p : {TAUX_NAISSANCE, TAUX_CLONAGE, probaCapteurs, probaAccessoires})
        if (!(p >= 0 && p <= 1)) throw std::invalid_argument("Probabilite hors de [0,1]");
    if (largeur < 1 || hauteur < 1 || population < 0)
        throw std::invalid_argument("Dimensions ou population invalides");
    double total = 0.;
    for (const auto &d : distribution) {
        if (!(d.probabilite >= 0 && d.probabilite <= 100))
            throw std::invalid_argument("Pourcentage hors de [0,100]");
        total += d.probabilite;
    }
    if (std::abs(total - 100.) > 1e-8) throw std::invalid_argument("La somme doit etre egale a 100%");
}

void ConfigurationAquarium::lire(std::istream &entree)
{
    std::string ligne;
    while (std::getline(entree, ligne)) {
        // Ignore les commentaires de fin de ligne du fichier de configuration.
        std::istringstream valeurs(ligne.substr(0, ligne.find('#')));
        std::string cle;
        if (!(valeurs >> cle)) continue;
        if (cle == "graine") {
            long long n;
            if (!(valeurs >> n) || n < 0 || n > UINT_MAX) throw std::invalid_argument("Graine invalide");
            graine = static_cast<unsigned>(n);
        }
        else if (cle == "largeur") valeurs >> largeur;
        else if (cle == "hauteur") valeurs >> hauteur;
        else if (cle == "population") valeurs >> population;
        else if (cle == "naissance") valeurs >> TAUX_NAISSANCE;
        else if (cle == "clonage") valeurs >> TAUX_CLONAGE;
        else if (cle == "capteurs") valeurs >> probaCapteurs;
        else if (cle == "accessoires") valeurs >> probaAccessoires;
        else if (cle == "distribution")
            for (auto &d : distribution) valeurs >> d.probabilite;
        else {
            const auto p = std::find_if(std::begin(plages), std::end(plages),
                                        [&](const Plage &v){ return cle == v.nom; });
            if (p == std::end(plages)) throw std::invalid_argument("Parametre inconnu : " + cle);
            auto &v = this->*p->champ;
            valeurs >> v.min >> v.max;
        }
        // Refuse les valeurs manquantes et tout contenu superflu apres les valeurs attendues.
        std::string extra;
        if (!valeurs || valeurs >> extra) throw std::invalid_argument("Valeur invalide : " + cle);
    }
    if (entree.bad()) throw std::runtime_error("Erreur de lecture de la configuration");
    valider();
}

void ConfigurationAquarium::ecrire(std::ostream &out) const
{
    // Preserve la precision des doubles pour pouvoir relire la configuration.
    out << std::setprecision(17) << "graine " << graine << "\nlargeur " << largeur
        << "\nhauteur " << hauteur << "\npopulation " << population
        << "\nnaissance " << TAUX_NAISSANCE << "\nclonage " << TAUX_CLONAGE
        << "\ncapteurs " << probaCapteurs << "\naccessoires " << probaAccessoires << "\ndistribution";
    for (const auto &d : distribution) out << ' ' << d.probabilite;
    out << '\n';
    for (const auto &p : plages) out << p.nom << ' ' << (this->*p.champ).min << ' ' << (this->*p.champ).max << '\n';
}
