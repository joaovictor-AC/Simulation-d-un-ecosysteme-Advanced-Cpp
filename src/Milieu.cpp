#include "Milieu.h"
#include "Aleatoire.h"
#include "FabriqueBestioles.h"
#include "FabriqueComportements.h"
#include <utility>
#include <memory>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <map>

const T Milieu::white[] = {(T)255, (T)255, (T)255};

Milieu::Milieu(int _width, int _height) : UImg(_width, _height, 1, 3),
                                          width(_width), height(_height),
                                          mortsAge(0), mortsCollision(0), fabrique(nullptr)
{

   cout << "const Milieu" << endl;

   std::srand(time(NULL));
}

Milieu::~Milieu(void)
{

   cout << "dest Milieu" << endl;
}

void Milieu::step(const std::function<void(const Bestiole &)> &onMort)
{

   cimg_forXY(*this, x, y) fillC(x, y, 0, white[0], white[1], white[2]);

   //////////////// COLLISION ////////////////////////////////

   for (size_t i = 0; i < listeBestioles.size(); i++)
   {
      for (size_t j = i + 1; j < listeBestioles.size(); j++) // chaque paire une seule fois
      {
         if (i != j) {
            Bestiole &a = *listeBestioles[i]; // Bestiole 1
            Bestiole &b = *listeBestioles[j]; // Bestiole 2

            if (!a.enCollision(b))
               continue;

            a.collision(b);
            b.collision(a);

            if (a.estMorte())
               ++mortsCollision;
            if (b.estMorte())
               ++mortsCollision;
         }
      }
   }

   ////////////////////////////////////////////////////////////////

   for (std::vector<std::unique_ptr<Bestiole>>::iterator it = listeBestioles.begin(); it != listeBestioles.end(); ++it)
   {

      (*it)->action(*this);
      (*it)->draw(*this);

   } // for

   std::vector<std::unique_ptr<Bestiole>> clones;

   for (std::vector<std::unique_ptr<Bestiole>>::iterator it = listeBestioles.begin(); it != listeBestioles.end(); ++it)
   {
      if ((*it)->estMorte())
         continue;

      (*it)->vieillir();
      if ((*it)->getAge() >= (*it)->getAgeLimite())
      {
         (*it)->mourir();
         ++mortsAge; // mort de vieillesse
      }

      // clonage aléatoire (check si ajouté à la liste des bestioles)
      if (!(*it)->estMorte() && fabrique && Aleatoire::evenement(fabrique->getConfiguration().TAUX_CLONAGE))
      {
         clones.push_back((*it)->clone());   // ajoute apres la boucle : push_back invaliderait « it »
      }
   }

   if (onMort)
      for (const auto &b : listeBestioles)
         if (b->estMorte())
            onMort(*b);

   // Les parcours sont termines : les effacements ne peuvent plus invalider leurs iterateurs.
   listeBestioles.erase(
       std::remove_if(listeBestioles.begin(), listeBestioles.end(),
                      [](const std::unique_ptr<Bestiole> &b)
                      { return b->estMorte(); }),
       listeBestioles.end());

   // Les clones gardent la position de leur parent (pas d'initCoords)
   for (std::unique_ptr<Bestiole> &c : clones)
      listeBestioles.push_back(std::move(c));

      
   if (fabrique && Aleatoire::evenement(fabrique->getConfiguration().TAUX_NAISSANCE))
   {
      addMember(fabrique->creerBestiole());
      listeBestioles.back()->draw(*this);
   }
}

int Milieu::nbVoisins(const Bestiole &b)
{

   int nb = 0;

   for (std::vector<std::unique_ptr<Bestiole>>::iterator it = listeBestioles.begin(); it != listeBestioles.end(); ++it)
      if (!(b == **it) && b.jeTeVois(**it))
         ++nb;

   return nb;
}

bool Milieu::tuerBestiole(int id)
{
    for (std::unique_ptr<Bestiole> &b : listeBestioles)
    {
        if (b->getId() == id)
        {
            b->mourir();
            return true;
        }
    }

   return false;
}

// bool Milieu::clonerBestiole(int id)
// {
//     for (Bestiole &b : listeBestioles)
//     {
//         if (b.getId() == id && !b.estMorte())
//         {
//             Bestiole enfant = b.clone();

//             listeBestioles.push_back(std::move(enfant));

//             return true;
//         }
//     }
//     return false;
// }
bool Milieu::naissance()
{
    if (!fabrique)
        return false;

    addMember(fabrique->creerBestiole());
    listeBestioles.back()->draw(*this);

    return true;
}


bool Milieu::clonerBestiole(int id)
{
    for (size_t i = 0; i < listeBestioles.size(); ++i)
    {
        if (listeBestioles[i]->getId() == id &&
            !listeBestioles[i]->estMorte())
        {
            std::unique_ptr<Bestiole> enfant = listeBestioles[i]->clone();

            // Donner une nouvelle position au clone
            enfant->initCoords(width, height);
            //affichage de l'ID du clone permet de repérer dans la sim si elle a été bien clonée ou pas
            cout << "Original ID : " << listeBestioles[i]->getId() << endl;
            cout << "Clone ID : " << enfant->getId() << endl;
            listeBestioles.push_back(std::move(enfant));

         return true;
      }
   }

   return false;
}

bool Milieu::changerPersonnalite(int id, TypeComportement type)
{
    for (std::unique_ptr<Bestiole> &b : listeBestioles)
    {
        if (b->getId() == id && !b->estMorte())
        {
            std::unique_ptr<Comportement> nouveau =
                FabriqueComportements::creer(type);

            if (!nouveau)
               return false;

            b->setComportement(std::move(nouveau));

         return true;
      }
   }

   return false;
}

std::map<TypeComportement, double> Milieu::getPourcentagesComportements() const
{
   std::map<TypeComportement, double> pourcentages = {
       {TypeComportement::GREGAIRE, 0.},
       {TypeComportement::PEUREUSE, 0.},
       {TypeComportement::KAMIKAZE, 0.},
       {TypeComportement::PREVOYANTE, 0.},
       {TypeComportement::MULTIPLE, 0.}};

   std::size_t total = 0;

   for (const auto &b : listeBestioles)
   {
      if (b->estMorte())
         continue;

      ++pourcentages[b->getComportement().getType()];
      ++total;
   }

   if (total > 0)
   {
      for (auto &entree : pourcentages)
         entree.second = 100.0 * entree.second / total;
   }
   return pourcentages;
}
