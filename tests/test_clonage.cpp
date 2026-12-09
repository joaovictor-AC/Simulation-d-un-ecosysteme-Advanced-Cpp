#include "Aleatoire.h"
#include "FabriqueBestiolesStd.h"
#include "Milieu.h"
#include <cassert>
#include <iostream>

int main()
{
    // Plusieurs graines verifient que les clones peuvent occuper les quatre quadrants.
    bool quadrants[2][2] = {};
    for (unsigned graine = 0; graine < 300; ++graine) {
        Aleatoire::initialiser(graine);
        ConfigurationAquarium config;
        config.TAUX_NAISSANCE = 0;
        config.TAUX_CLONAGE = 1;
        FabriqueBestiolesStd fabrique(config);
        Milieu milieu(200, 160);
        milieu.setFabrique(&fabrique);
        milieu.addMember(fabrique.creerBestiole());
        milieu.step();
        const auto &population = milieu.getBestioles();
        assert(population.size() == 2 && milieu.getClonages() == 1);
        assert(milieu.clonerBestiole(population[0]->getId()));
        // Verifie les memes invariants pour le clonage spontane et manuel.
        for (unsigned i = 1; i <= 2; ++i) {
            const auto &clone = *population[i];
            assert(clone.getId() != population[0]->getId() && clone.getAge() == 0);
            assert(clone.getTaille() == population[0]->getTaille());
            assert(clone.getX() >= 0 && clone.getX() <= 199);
            assert(clone.getY() >= 0 && clone.getY() <= 159);
            assert(population[0]->distance(clone) > 0);
            quadrants[clone.getX() >= 100][clone.getY() >= 80] = true;
        }
    }
    for (auto &ligne : quadrants) assert(ligne[0] && ligne[1]);
    std::cout << "Clonage spontane et manuel : 300 graines OK\n";
}
