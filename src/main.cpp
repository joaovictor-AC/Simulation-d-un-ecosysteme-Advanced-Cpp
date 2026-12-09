#include "Aquarium.h"
#include "Milieu.h"
#include "FabriqueBestiolesStd.h"
#include "Statistiques.h"
#include "Aleatoire.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char **argv)
{
    try {
        ConfigurationAquarium config;
        // Graine aleatoire, sauf si le fichier en fournit une pour rejouer les tirages.
        config.graine = std::random_device{}();
        if (argc == 2) {
            std::ifstream fichier(argv[1]);
            if (!fichier) throw std::runtime_error("Configuration introuvable");
            config.lire(fichier);
        } else if (argc == 1) {
            const char *noms[] = {"Gregaire", "Peureuse", "Kamikaze", "Prevoyante", "Multiple"};
            for (std::size_t i = 0; i < config.distribution.size(); ++i) {
                std::cout << "Probabilite " << noms[i] << " (%) : ";
                int valeur;
                if (!(std::cin >> valeur)) throw std::invalid_argument("Saisir un pourcentage entier");
                if (valeur < 0 || valeur > 100) throw std::invalid_argument("Pourcentage hors de [0,100]");
                config.distribution[i].probabilite = valeur;
            }
        } else throw std::invalid_argument("Usage : build/main [configuration.txt]");

        // Declaree avant l'aquarium pour survivre au pointeur conserve par le milieu.
        FabriqueBestiolesStd fabrique(config);
        Aleatoire::initialiser(config.graine);
        Aquarium aquarium(config.largeur, config.hauteur, 30);
        aquarium.getMilieu().setFabrique(&fabrique);
        for (int i = 0; i < config.population; ++i)
            aquarium.getMilieu().addMember(fabrique.creerBestiole());
        Statistiques statistiques(config);
        std::cout << "Resultats : " << statistiques.dossier() << '\n';
        aquarium.run(statistiques);
    } catch (const std::exception &erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
        return 1;
    }
}
