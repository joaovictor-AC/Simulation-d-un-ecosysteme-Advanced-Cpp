#include "Aquarium.h"
#include "Milieu.h"
#include "Statistiques.h"
#include <exception>
#include <limits>
#include <iostream>

Aquarium::Aquarium(int width, int height, int _delay)
    : CImgDisplay(), flotte(new Milieu(width, height)), delay(_delay)
{
   assign(
       *flotte,
       "Simulation d'ecosysteme",
       0,
       false);
}

Aquarium::~Aquarium() = default;

void Aquarium::run(Statistiques &statistiques)
{

   std::cout << "running Aquarium" << std::endl;

   statistiques.enregistrerSimulation(0, *flotte);
   unsigned long long pas = 0;

   const auto enregistrerBestiole = [&](const Bestiole &b)
   {
      statistiques.enregistrerBestiole(b);
   };

   // Le pas zero inclut aussi les individus qui mourront au premier pas.
   for (const auto &b : flotte->getBestioles())
      enregistrerBestiole(*b);
   statistiques.sauvegarderBestioles();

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
            try
            {
               statistiques.copierAuPas(pas);
               std::cout << "Copies des CSV sauvegardees au pas " << pas << std::endl;
            }
            catch (const std::exception &erreur)
            {
               std::cerr << "Echec de la sauvegarde : " << erreur.what() << std::endl;
            }
         }
         else if (touche == cimg::keyN)
         {
            if (flotte->naissance())
               std::cout << "Nouvelle bestiole nee !" << std::endl;
         }
         else if (touche == cimg::keyM ||
                  touche == cimg::keyC ||
                  touche == cimg::keyP)
         {
            int id;

            std::cout << "\nIdentifiant de la Bestiole : ";

            if (!(std::cin >> id))
            {
               std::cout << "Identifiant invalide." << std::endl;
               std::cin.clear();
               std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            else
            {
               std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

               if (touche == cimg::keyM)
               {
                  if (flotte->tuerBestiole(id))
                     std::cout << "Bestiole marquee comme morte." << std::endl;
                  else
                     std::cout << "Bestiole introuvable." << std::endl;
               }

               else if (touche == cimg::keyC)
               {
                  if (flotte->clonerBestiole(id))
                     std::cout << "Bestiole clonee." << std::endl;
                  else
                     std::cout << "Bestiole introuvable ou deja morte." << std::endl;
               }

               else if (touche == cimg::keyP)
               {
                  int choix;

                  std::cout << "\nChoisir une personnalite :" << std::endl;
                  std::cout << "1 - Gregaire" << std::endl;
                  std::cout << "2 - Peureuse" << std::endl;
                  std::cout << "3 - Kamikaze" << std::endl;
                  std::cout << "4 - Prevoyante" << std::endl;
                  std::cout << "5 - Multiple" << std::endl;
                  std::cout << "Votre choix : ";

                  if (!(std::cin >> choix))
                  {
                     std::cout << "Choix invalide." << std::endl;
                     std::cin.clear();
                     std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                  }
                  else
                  {
                     std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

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
                        std::cout << "Personnalite invalide." << std::endl;
                     }

                     if (choixValide)
                     {
                        if (flotte->changerPersonnalite(id, type))
                           std::cout << "Personnalite modifiee." << std::endl;
                        else
                           std::cout << "Bestiole introuvable ou deja morte." << std::endl;
                     }
                  }
               }
            }
         }
         // Consomme la touche pour ne pas repeter la commande au pas suivant.
         set_key();
      }

      ++pas;
      // Capture les morts avant suppression, puis actualise les survivants.
      flotte->step(enregistrerBestiole);
      for (const auto &b : flotte->getBestioles())
         enregistrerBestiole(*b);
      statistiques.sauvegarderBestioles();

      statistiques.enregistrerSimulation(pas, *flotte);

      if (is_resized())
         resize();

      display(*flotte);
      wait(delay);
   }

   statistiques.terminer();
}
