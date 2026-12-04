#include "Aquarium.h"
#include "Milieu.h"
#include "Statistiques.h"
#include <exception>
#include <limits>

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

   Statistiques statistiques;
   unsigned long long pas = 0;

   const auto enregistrerBestiole = [&](const Bestiole &b)
   {
      statistiques.enregistrerBestiole(b);
   };

   // Le pas zero inclut aussi les individus qui mourront au premier pas.
   for (const Bestiole &b : flotte->getBestioles())
      enregistrerBestiole(b);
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
               cout << "Copies des CSV sauvegardees au pas " << pas << endl;
            }
            catch (const std::exception &erreur)
            {
               cerr << "Echec de la sauvegarde : " << erreur.what() << endl;
            }
         }
         else if (touche == cimg::keyN)
         {
            if (flotte->naissance())
               cout << "Nouvelle bestiole nee !" << endl;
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
      for (const Bestiole &b : flotte->getBestioles())
         enregistrerBestiole(b);
      statistiques.sauvegarderBestioles();

      statistiques.enregistrerSimulation(pas, *flotte);

      display(*flotte);
      wait(delay);
   }

   statistiques.terminer();
}
