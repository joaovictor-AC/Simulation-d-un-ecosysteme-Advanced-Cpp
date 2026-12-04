#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include <fstream>
#include <map>
#include <string>

class Bestiole;
class Milieu;

class Statistiques
{
private:
    std::ofstream fichierSimulation;
    std::map<int, std::string> lignesBestioles;
public:
    Statistiques();
    ~Statistiques();

    void copierFichier(const std::string &source, const std::string &destination);
    void enregistrerBestiole(const Bestiole& b);
    void enregistrerSimulation(unsigned long long pas, const Milieu& milieu);
    void sauvegarderBestioles();
    void copierAuPas(unsigned long long pas);
    void terminer();
};

#endif
