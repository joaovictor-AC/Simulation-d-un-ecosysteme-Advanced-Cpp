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

#include "ConfigurationAquarium.h"
#include <ctime>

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

Statistiques::Statistiques(const ConfigurationAquarium &config)
{
   if (::mkdir("results", 0777) != 0 && errno != EEXIST)
      throw std::runtime_error(std::string("Impossible de creer results/ : ") + std::strerror(errno));

   const auto maintenant = std::time(nullptr);
   char date[32];
   const auto *local = std::localtime(&maintenant);
   if (!local || !std::strftime(date, sizeof date, "%Y-%m-%d_%H%M%S", local))
      throw std::runtime_error("Date indisponible");
   // Le suffixe distingue les executions lancees dans la meme seconde.
   for (unsigned i = 0; ; ++i) {
      repertoire = std::string("results/") + date + "_" + std::to_string(i);
      if (::mkdir(repertoire.c_str(), 0777) == 0) break;
      if (errno != EEXIST) throw std::runtime_error("Creation impossible : " + repertoire);
   }
   std::ofstream parametres(repertoire + "/configuration.txt");
   config.ecrire(parametres);
   parametres.close();
   if (!parametres) throw std::runtime_error("Ecriture impossible : configuration.txt");
   fichierSimulationCsv = repertoire + "/simulation_statistiques.csv";
   fichierBestiolesCsv = repertoire + "/bestiole_statistiques.csv";
   fichierSimulation.open(fichierSimulationCsv);
   if (!fichierSimulation)
      throw std::runtime_error(std::string("Impossible d'ouvrir ") + fichierSimulationCsv);

   fichierSimulation << "pas,population,mort_age,mort_collision,mort_externe,naissances,clones,gregaire,peureuse,kamikaze,prevoyante,multiple\n";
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
         << b.getTaille() << ','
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
   // Remplace l'etat precedent ; les morts restent dans le bilan final.
   lignesBestioles[b.getId()] = ligne.str();
}

void Statistiques::enregistrerSimulation(unsigned long long pas, const Milieu &milieu)
{
   const auto pourcentages = milieu.getPourcentagesComportements();

   fichierSimulation << pas << ','
                     << milieu.getBestioles().size() << ','
                     << milieu.getMortsAge() << ','
                     << milieu.getMortsCollision() << ','
                     << milieu.getMortsExternes() << ','
                     << milieu.getNaissances() << ','
                     << milieu.getClonages() << ','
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
   file_bestiole << "id,age,age_limite,x,y,taille,vitesse_effective,orientation,proba_mort_collision,comportement,camouflage,yeux,oreilles,carapace,nageoires,etat\n";
   for (const auto &entree : lignesBestioles)
      file_bestiole << entree.second;

   file_bestiole.close();
   if (!file_bestiole)
      throw std::runtime_error(std::string("Impossible d'ecrire ") + fichierBestiolesCsv);
}

void Statistiques::copierAuPas(unsigned long long pas)
{
   // Rend le dernier pas disponible sur disque avant la copie.
   fichierSimulation.flush();
   if (!fichierSimulation)
      throw std::runtime_error("Impossible de finaliser les statistiques avant la copie");

   const std::string suffixe = "_pas_" + std::to_string(pas) + ".csv";
   const std::string simulation = repertoire + "/simulation_statistiques" + suffixe;
   const std::string bestioles = repertoire + "/bestiole_statistiques" + suffixe;
   copierFichier(fichierSimulationCsv, simulation);
   copierFichier(fichierBestiolesCsv, bestioles);
}

void Statistiques::terminer()
{
   fichierSimulation.close();
   if (!fichierSimulation)
      throw std::runtime_error("Impossible de finaliser les fichiers de statistiques");
}
