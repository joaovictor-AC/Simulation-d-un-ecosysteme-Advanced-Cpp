#include "Aquarium.h"
#include "Milieu.h"
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>

Aquarium::Aquarium(int width, int height, int _delay) : CImgDisplay(), delay(_delay)
{

   int screenWidth = 1280;  // screen_width();
   int screenHeight = 1024; // screen_height();

   cout << "const Aquarium" << endl;

   flotte = new Milieu(width, height);
   assign(*flotte, "Simulation d'ecosysteme");

   move(static_cast<int>((screenWidth - width) / 2), static_cast<int>((screenHeight - height) / 2));
}

Aquarium::~Aquarium(void)
{

   delete flotte;

   cout << "dest Aquarium" << endl;
}

void Aquarium::run(void)
{

   cout << "running Aquarium" << endl;

   std::ofstream file_simulation("simulation_statistiques.csv");

   if (!file_simulation)
   {
      throw std::runtime_error("Impossible d'ouvrir le fichier « simulation_statistiques.csv »");
   }

   file_simulation << "pas,population,mort_age,mort_collision\n";
   unsigned long long pas = 0;
   // Une seule ligne par identifiant, conservee aussi apres la mort.
   std::map<int, std::string> lignesBestioles;

   const auto enregistrerBestiole = [&](const Bestiole &b)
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
            << (b.estMorte() ? "morte" : "vivante") << '\n';
      lignesBestioles[b.getId()] = ligne.str();
   };

   const auto sauvegarderBestioles = [&]()
   {
      // Les lignes CSV ont une longueur variable : reecrire le tableau actualise.
      std::ofstream file_bestiole("bestiole_statistiques.csv", std::ios::trunc);
      if (!file_bestiole)
         throw std::runtime_error("Impossible d'ouvrir le fichier « bestiole_statistiques.csv »");

      file_bestiole << "id,age,age_limite,x,y,vitesse_effective,orientation,proba_mort_collision,comportement,camouflage,etat\n";
      for (const auto &entree : lignesBestioles)
         file_bestiole << entree.second;

      file_bestiole.close();
      if (!file_bestiole)
         throw std::runtime_error("Impossible d'ecrire le fichier « bestiole_statistiques.csv »");
   };

   // Le pas zero inclut aussi les individus qui mourront au premier pas.
   for (const Bestiole &b : flotte->getBestioles())
      enregistrerBestiole(b);
   sauvegarderBestioles();

   while (!is_closed())
   {

      // cout << "iteration de la simulation" << endl;

      if (is_key())
      {
         cout << "Vous avez presse la touche " << static_cast<unsigned char>(key());
         cout << " (" << key() << ")" << endl;
         if (is_keyESC())
         {
            close();
            break;
         }
      }

      ++pas;
      flotte->step(enregistrerBestiole);
      // Apres step(), la population inclut les nouveaux individus et les clones.
      for (const Bestiole &b : flotte->getBestioles())
         enregistrerBestiole(b);
      sauvegarderBestioles();

      file_simulation << pas << ',' << flotte->getBestioles().size() << ',' << flotte->getMortsAge() << ',' << flotte->getMortsCollision() << '\n';

      if (!file_simulation)
         throw std::runtime_error("Impossible d'ecrire les statistiques de simulation");

      display(*flotte);
      wait(delay);
   }

   file_simulation.close();
   if (!file_simulation)
      throw std::runtime_error("Impossible de finaliser les fichiers de statistiques");
}
