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
#include <memory>



class FabriqueBestioles;
// Possede la population et gere son evolution a chaque pas.
class Milieu : public UImg
{

private :
   static const T          white[];

   int                     width, height;
   std::vector<std::unique_ptr<Bestiole>>   listeBestioles;   // pointeurs : une espece derivee n'est pas tronquee

   int mortsExternes = 0, naissances = 0, clonages = 0;
   void avancer();
   void ajouterClone(std::unique_ptr<Bestiole> clone);
   int   mortsAge;
   int   mortsCollision;

   const FabriqueBestioles * fabrique;   // non possedee ; nullptr = pas de naissances

public :
   Milieu( int _width, int _height );
   ~Milieu( void );

   int getWidth( void ) const { return width; };
   int getHeight( void ) const { return height; };

   void setFabrique( const FabriqueBestioles * f ) { fabrique = f; }

   std::vector<std::unique_ptr<Bestiole>> &getBestioles(void) { return listeBestioles; };
   const std::vector<std::unique_ptr<Bestiole>> &getBestioles(void) const { return listeBestioles; }

   int getMortsExternes() const { return mortsExternes; }
   int getNaissances() const { return naissances; }
   int getClonages() const { return clonages; }
   int getMortsAge(void) const { return mortsAge; }
   int getMortsCollision(void) const { return mortsCollision; }
   std::map<TypeComportement, double> getPourcentagesComportements() const;

   // Notifie les morts avant de supprimer les individus concernes.
   void step(const std::function<void(const Bestiole &)> &onMort = {});

   void addMember(std::unique_ptr<Bestiole> b)
   {
      b->initCoords(width, height);
      listeBestioles.push_back(std::move(b));
   }


   bool tuerBestiole(int id);
   bool naissance();
   bool clonerBestiole(int id);
   bool changerPersonnalite(int id, TypeComportement type);
   
};


#endif
