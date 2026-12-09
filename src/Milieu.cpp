#include "Milieu.h"
#include "Aleatoire.h"
#include "FabriqueBestioles.h"
#include "FabriqueComportements.h"
#include <utility>
#include <memory>
#include <set>
#include <limits>
#include <stdexcept>
#include <algorithm>
#include <map>
#include <cmath>

const T Milieu::white[] = {(T)255, (T)255, (T)255};

Milieu::Milieu(int _width, int _height) : UImg(_width, _height, 1, 3),
                                          width(_width), height(_height),
                                          mortsAge(0), mortsCollision(0), fabrique(nullptr)
{}

Milieu::~Milieu(void) = default;

void Milieu::step(const std::function<void(const Bestiole &)> &onMort)
{

   cimg_forXY(*this, x, y) fillC(x, y, 0, white[0], white[1], white[2]);

   // Les collisions precedent le vieillissement : un mort n'est compte qu'une fois.
   avancer();
   std::vector<std::unique_ptr<Bestiole>> clones;

   for (const auto &parent : listeBestioles) {
      if (parent->estMorte()) continue;
      parent->vieillir();
      if (parent->estMorte()) {
         ++mortsAge;
      } else if (fabrique && Aleatoire::evenement(fabrique->getConfiguration().TAUX_CLONAGE)) {
         clones.push_back(parent->clone());
      }
   }

   // Enregistre le dernier etat tant que les individus existent encore.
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

   // Insertion differee : iterateurs valides et nouveau-nes inactifs jusqu'au prochain pas.
   for (std::unique_ptr<Bestiole> &c : clones)
   {
      ajouterClone(std::move(c));
   }

   if (fabrique && Aleatoire::evenement(fabrique->getConfiguration().TAUX_NAISSANCE))
   {
      naissance();
   }
   for (const auto &b : listeBestioles) b->draw(*this);
}

bool Milieu::tuerBestiole(int id)
{
    for (std::unique_ptr<Bestiole> &b : listeBestioles)
    {
        if (b->getId() == id && !b->estMorte())
        {
            b->mourir();
            ++mortsExternes;
            return true;
        }
    }

   return false;
}

bool Milieu::naissance()
{
    if (!fabrique)
        return false;

    addMember(fabrique->creerBestiole());
    ++naissances;

    return true;
}


void Milieu::ajouterClone(std::unique_ptr<Bestiole> clone)
{
   // Evite la position du parent, sauf dans un milieu 1x1 ou elle est inevitable.
   const double xParent = clone->getX(), yParent = clone->getY();
   do {
      clone->initCoords(width, height);
   } while ((width > 1 || height > 1) &&
            clone->getX() == xParent && clone->getY() == yParent);
   listeBestioles.push_back(std::move(clone));
   ++clonages;
}

bool Milieu::clonerBestiole(int id)
{
   for (const auto &parent : listeBestioles) {
      if (parent->getId() == id && !parent->estMorte()) {
         ajouterClone(parent->clone());
         return true;
      }
   }
   return false;
}

bool Milieu::changerPersonnalite(int id, TypeComportement type)
{
   for (auto &b : listeBestioles) {
      if (b->getId() == id && !b->estMorte()) {
         auto nouveau = FabriqueComportements::creer(type);
         if (!nouveau) return false;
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

void Milieu::avancer()
{
   if (listeBestioles.empty()) return;
   double vitesseMax = 0.;
   double tailleMin = listeBestioles.front()->getTaille();
   // Une decision par individu avant les deplacements, quel que soit le nombre de sous-pas.
   for (auto &b : listeBestioles) {
      b->choisirMouvement(*this);
      vitesseMax = std::max(vitesseMax, b->getVitesseEffective());
      tailleMin = std::min(tailleMin, b->getTaille());
   }

   // Trajet par sous-pas limite au quart de la plus petite taille pour limiter les collisions manquees.
   const double nombre = std::ceil(4. * vitesseMax / tailleMin);
   if (!(nombre < std::numeric_limits<int>::max()))
      throw std::invalid_argument("Vitesse trop grande pour la taille des bestioles");
   const int subdivisions = std::max(1, static_cast<int>(nombre));
   // Une collision par contact continu ; un nouveau contact autorise un autre tirage.
   std::set<std::pair<size_t, size_t>> contacts;
   // Controle les contacts avant le premier deplacement et apres chaque sous-pas.
   for (int k = 0; k <= subdivisions; ++k) {
      for (size_t i = 0; i < listeBestioles.size(); ++i)
         for (size_t j = i + 1; j < listeBestioles.size(); ++j) {
            Bestiole &a = *listeBestioles[i], &b = *listeBestioles[j];
            const auto paire = std::make_pair(i, j);
            if (!a.enCollision(b)) { contacts.erase(paire); continue; }
            if (!contacts.insert(paire).second) continue;
            // Les deux subissent le choc, meme si le premier tirage tue l'un d'eux.
            a.collision(b);
            b.collision(a);
            mortsCollision += a.estMorte() + b.estMorte();
         }
      if (k < subdivisions)
         for (auto &b : listeBestioles) b->bouge(width, height, 1. / subdivisions);
   }
}
