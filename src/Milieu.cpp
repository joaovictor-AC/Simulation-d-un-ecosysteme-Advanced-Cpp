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

   // Ajouter apres les parcours pour ne pas invalider leurs iterateurs.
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
   // Le clone peut apparaitre partout dans l'aquarium.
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
   for (auto &b : listeBestioles) {
      b->choisirMouvement(*this);
      vitesseMax = std::max(vitesseMax, b->getVitesseEffective());
      tailleMin = std::min(tailleMin, b->getTaille());
   }

   // Une decision de comportement par pas. Limiter le trajet entre deux controles.
   const double nombre = std::ceil(4. * vitesseMax / tailleMin);
   if (!(nombre < std::numeric_limits<int>::max()))
      throw std::invalid_argument("Vitesse trop grande pour la taille des bestioles");
   const int subdivisions = std::max(1, static_cast<int>(nombre));
   std::set<std::pair<size_t, size_t>> contacts;
   for (int k = 0; k <= subdivisions; ++k) {
      for (size_t i = 0; i < listeBestioles.size(); ++i)
         for (size_t j = i + 1; j < listeBestioles.size(); ++j) {
            Bestiole &a = *listeBestioles[i], &b = *listeBestioles[j];
            const auto paire = std::make_pair(i, j);
            if (!a.enCollision(b)) { contacts.erase(paire); continue; }
            if (!contacts.insert(paire).second) continue;
            a.collision(b);
            b.collision(a);
            mortsCollision += a.estMorte() + b.estMorte();
         }
      if (k < subdivisions)
         for (auto &b : listeBestioles) b->bouge(width, height, 1. / subdivisions);
   }
}
