#ifndef STATISTIQUES_H
#define STATISTIQUES_H

#include <fstream>
#include <map>
#include <string>

struct ConfigurationAquarium;
class Bestiole;
class Milieu;

// Conserve l'historique du milieu et le dernier etat de chaque individu en CSV.
class Statistiques
{
private:
    std::string repertoire, fichierSimulationCsv, fichierBestiolesCsv;
    std::ofstream fichierSimulation;
    std::map<int, std::string> lignesBestioles;
public:
    explicit Statistiques(const ConfigurationAquarium &config);
    const std::string &dossier() const { return repertoire; }
    ~Statistiques();

    void copierFichier(const std::string &source, const std::string &destination);
    void enregistrerBestiole(const Bestiole& b);
    void enregistrerSimulation(unsigned long long pas, const Milieu& milieu);
    void sauvegarderBestioles();
    void copierAuPas(unsigned long long pas);
    void terminer();
};

#endif
