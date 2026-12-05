#ifndef _MILIEU_H_
#define _MILIEU_H_

#include "UImg.h"
#include "Bestiole.h"
#include "Comportement.h"
#include "distributionComportement.h"

#include <iostream>
#include <functional>
#include <map>
#include <vector>
#include <utility>
#include "ConfigurationAquarium.h"


using namespace std;



class FabriqueBestioles;
class Milieu : public UImg
{

private:
   static const T white[];

   int width, height;
   std::vector<Bestiole> listeBestioles;

   int mortsAge;
   int mortsCollision;

   const FabriqueBestioles *fabrique; // non possedee ; nullptr = naissances avec Bestiole()s
   ConfigurationAquarium config; // Ou const ConfigurationAquarium& si passée par référence
   void setConfiguration(const ConfigurationAquarium& cfg) { config = cfg; }

public:
   Milieu(int _width, int _height);
   ~Milieu(void);

   int getWidth(void) const { return width; };
   int getHeight(void) const { return height; };

   void setFabrique(const FabriqueBestioles *f) { fabrique = f; }

   std::vector<Bestiole> &getBestioles(void) { return listeBestioles; };
   const std::vector<Bestiole> &getBestioles(void) const { return listeBestioles; }

   int getMortsAge(void) const { return mortsAge; }
   int getMortsCollision(void) const { return mortsCollision; }
   std::map<TypeComportement, double> getPourcentagesComportements() const;

   // Signale les morts avant leur suppression, sans copier ni changer leur identite.
   void step(const std::function<void(const Bestiole &)> &onMort = {});

   void addMember(Bestiole b)
   {
      listeBestioles.push_back(std::move(b));
      listeBestioles.back().initCoords(width, height);
   }
   int nbVoisins(const Bestiole &b);
   
   bool tuerBestiole(int id);
   bool naissance();
   bool clonerBestiole(int id);
   bool changerPersonnalite(int id, TypeComportement type);
   
};

#endif
