#include "Statistiques.h"
#include "Bestiole.h"
#include "Milieu.h"

#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <cerrno>
#include <cstring>
#include <sys/stat.h>

namespace
{
   const char *const fichierSimulationCsv = "results/simulation_statistiques.csv";
   const char *const fichierBestiolesCsv = "results/bestiole_statistiques.csv";
}

void Statistiques::copierFichier(const std::string &source, const std::string &destination)
{
   std::ifstream entree(source, std::ios::binary);
   if (!entree)
      throw std::runtime_error("Impossible de lire " + source);

   std::ofstream sortie(destination, std::ios::binary | std::ios::trunc);
   if (!sortie)
      throw std::runtime_error("Impossible de creer " + destination);

   char buffer[8192];
   while (entree.read(buffer, sizeof buffer) || entree.gcount() > 0)
   {
      sortie.write(buffer, entree.gcount());
      if (!sortie)
         throw std::runtime_error("Impossible d'ecrire " + destination);
   }
   if (entree.bad() || !entree.eof())
      throw std::runtime_error("Erreur de lecture de " + source);

   sortie.close();
   if (!sortie)
      throw std::runtime_error("Impossible de finaliser " + destination);
}

Statistiques::Statistiques()
{
   if (::mkdir("results", 0777) != 0 && errno != EEXIST)
      throw std::runtime_error(std::string("Impossible de creer results/ : ") + std::strerror(errno));

   fichierSimulation.open(fichierSimulationCsv);
   if (!fichierSimulation)
      throw std::runtime_error(std::string("Impossible d'ouvrir ") + fichierSimulationCsv);

   fichierSimulation << "pas,population,mort_age,mort_collision,gregaire,peureuse,kamikaze,prevoyante,multiple\n";
   if (!fichierSimulation)
      throw std::runtime_error(std::string("Impossible d'ecrire ") + fichierSimulationCsv);
}

// Le flux se ferme automatiquement, y compris si une exception est lancee.
Statistiques::~Statistiques() = default;

void Statistiques::enregistrerBestiole(const Bestiole &b)
{
   std::ostringstream ligne;
   ligne.imbue(std::locale::classic());
   ligne << std::setprecision(std::numeric_limits<double>::max_digits10)
         << b.getId() << ','
         << b.getAge() << ',' << b.getAgeLimite() << ','
         << b.getX() << ',' << b.getY() << ','
         << b.getVitesseEffective() << ','
         << b.getOrientation() << ','
         << b.getProbaMortCollision() << ','
         << b.getComportement().getNom() << ','
         << b.getCamouflage() << ','
         << b.getYeux() << ','
         << b.getOreilles() << ','
         << b.getCarapace() << ','
         << b.getNageoires() << ','
         << (b.estMorte() ? "morte" : "vivante") << '\n';
   lignesBestioles[b.getId()] = ligne.str();
}

void Statistiques::enregistrerSimulation(unsigned long long pas, const Milieu &milieu)
{
   const auto pourcentages = milieu.getPourcentagesComportements();

   fichierSimulation << pas << ','
                     << milieu.getBestioles().size() << ','
                     << milieu.getMortsAge() << ','
                     << milieu.getMortsCollision() << ','
                     << pourcentages.at(TypeComportement::GREGAIRE) << ','
                     << pourcentages.at(TypeComportement::PEUREUSE) << ','
                     << pourcentages.at(TypeComportement::KAMIKAZE) << ','
                     << pourcentages.at(TypeComportement::PREVOYANTE) << ','
                     << pourcentages.at(TypeComportement::MULTIPLE) << '\n';
   if (!fichierSimulation)
      throw std::runtime_error("Impossible d'ecrire les statistiques de simulation");
}

void Statistiques::sauvegarderBestioles()
{
   // Les lignes CSV ont une longueur variable : reecrire le tableau actualise.
   std::ofstream file_bestiole(fichierBestiolesCsv, std::ios::trunc);
   if (!file_bestiole)
      throw std::runtime_error(std::string("Impossible d'ouvrir ") + fichierBestiolesCsv);
   file_bestiole << "id,age,age_limite,x,y,vitesse_effective,orientation,proba_mort_collision,comportement,camouflage,yeux,oreilles,carapace,nageoires,etat\n";
   for (const auto &entree : lignesBestioles)
      file_bestiole << entree.second;

   file_bestiole.close();
   if (!file_bestiole)
      throw std::runtime_error(std::string("Impossible d'ecrire ") + fichierBestiolesCsv);
}

void Statistiques::copierAuPas(unsigned long long pas)
{
   fichierSimulation.flush();
   if (!fichierSimulation)
      throw std::runtime_error("Impossible de finaliser les statistiques avant la copie");

   const std::string suffixe = "_pas_" + std::to_string(pas) + ".csv";
   const std::string simulation = "results/simulation_statistiques" + suffixe;
   const std::string bestioles = "results/bestiole_statistiques" + suffixe;
   copierFichier(fichierSimulationCsv, simulation);
   copierFichier(fichierBestiolesCsv, bestioles);
}

void Statistiques::terminer()
{
   fichierSimulation.close();
   if (!fichierSimulation)
      throw std::runtime_error("Impossible de finaliser les fichiers de statistiques");
}
