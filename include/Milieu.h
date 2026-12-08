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

using namespace std;


class FabriqueBestioles;
class Milieu : public UImg
{

private :
   static const T          white[];

   int                     width, height;
   std::vector<std::unique_ptr<Bestiole>>   listeBestioles;   // pointeurs : une espece derivee n'est pas tronquee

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

   int getMortsAge(void) const { return mortsAge; }
   int getMortsCollision(void) const { return mortsCollision; }
   std::map<TypeComportement, double> getPourcentagesComportements() const;

   void step(const std::function<void(const Bestiole &)> &onMort = {});

   // void addMember( const Bestiole & b ) { listeBestioles.push_back(b); listeBestioles.back().initCoords(width, height); }
   void addMember(std::unique_ptr<Bestiole> b)
   {
      b->initCoords(width, height);
      listeBestioles.push_back(std::move(b));
   }
   int nbVoisins( const Bestiole & b );


   bool tuerBestiole(int id);
   bool naissance();
   bool clonerBestiole(int id);
   bool changerPersonnalite(int id, TypeComportement type);
   
};


#endif
