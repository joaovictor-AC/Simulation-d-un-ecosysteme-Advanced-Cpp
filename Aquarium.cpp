#include "Aquarium.h"
#include "Milieu.h"
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
   void copierFichier(const std::string &source, const std::string &destination)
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
}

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

      if (is_key())
      {
         const unsigned int touche = key();

         if (touche == cimg::keyESC)
         {
            close();
            break;
         }
         else if (touche == cimg::keyS)
         {
            file_simulation.flush();
            if (!file_simulation)
               throw std::runtime_error("Impossible de finaliser les statistiques avant la copie");

            const std::string suffixe = "_pas_" + std::to_string(pas) + ".csv";
            const std::string simulation = "simulation_statistiques" + suffixe;
            const std::string bestioles = "bestiole_statistiques" + suffixe;
            try
            {
               copierFichier("simulation_statistiques.csv", simulation);
               copierFichier("bestiole_statistiques.csv", bestioles);
               cout << "Copies du pas " << pas << " : " << simulation
                    << " et " << bestioles << endl;
            }
            catch (const std::exception &erreur)
            {
               cerr << "Echec de la sauvegarde : " << erreur.what() << endl;
            }
         }
         else if (touche == cimg::keyM ||
                touche == cimg::keyC ||
                touche == cimg::keyP)
         {
            int id;

            cout << "\nIdentifiant de la Bestiole : ";

            if (!(cin >> id))
            {
               cout << "Identifiant invalide." << endl;
               cin.clear();
               cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
            }
            else
            {
               cin.ignore(std::numeric_limits<streamsize>::max(), '\n');

               if (touche == cimg::keyM)
               {
                  if (flotte->tuerBestiole(id))
                     cout << "Bestiole marquee comme morte." << endl;
                  else
                     cout << "Bestiole introuvable." << endl;
               }

               else if (touche == cimg::keyC)
               {
                  if (flotte->clonerBestiole(id))
                     cout << "Bestiole clonee." << endl;
                  else
                     cout << "Bestiole introuvable ou deja morte." << endl;
               }

               else if (touche == cimg::keyP)
               {
                  int choix;

                  cout << "\nChoisir une personnalite :" << endl;
                  cout << "1 - Gregaire" << endl;
                  cout << "2 - Peureuse" << endl;
                  cout << "3 - Kamikaze" << endl;
                  cout << "4 - Prevoyante" << endl;
                  cout << "5 - Multiple" << endl;
                  cout << "Votre choix : ";

                  if (!(cin >> choix))
                  {
                     cout << "Choix invalide." << endl;
                     cin.clear();
                     cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
                  }
                  else
                  {
                     cin.ignore(std::numeric_limits<streamsize>::max(), '\n');

                     TypeComportement type;
                     bool choixValide = true;

                     switch (choix)
                     {
                        case 1:
                           type = TypeComportement::GREGAIRE;
                           break;

                        case 2:
                           type = TypeComportement::PEUREUSE;
                           break;

                        case 3:
                           type = TypeComportement::KAMIKAZE;
                           break;

                        case 4:
                           type = TypeComportement::PREVOYANTE;
                           break;

                        case 5:
                           type = TypeComportement::MULTIPLE;
                           break;

                        default:
                           choixValide = false;
                           cout << "Personnalite invalide." << endl;
                     }

                     if (choixValide)
                     {
                        if (flotte->changerPersonnalite(id, type))
                           cout << "Personnalite modifiee." << endl;
                        else
                           cout << "Bestiole introuvable ou deja morte." << endl;
                     }
                  }
               }
            }
         }
         set_key();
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
