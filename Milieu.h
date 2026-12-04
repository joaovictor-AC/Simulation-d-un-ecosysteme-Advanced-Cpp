#ifndef _MILIEU_H_
#define _MILIEU_H_


#include "UImg.h"
#include "Bestiole.h"
#include "distributionComportement.h"

#include <iostream>
#include <vector>
#include <utility>

using namespace std;


class FabriqueBestioles;


class Milieu : public UImg
{

private :
   static const T          white[];

   int                     width, height;
   std::vector<Bestiole>   listeBestioles;

   int   mortsAge;
   int   mortsCollision;

   const FabriqueBestioles * fabrique;   // non possedee ; nullptr = naissances avec Bestiole()    

public :
   Milieu( int _width, int _height );
   ~Milieu( void );

   int getWidth( void ) const { return width; };
   int getHeight( void ) const { return height; };

   void setFabrique( const FabriqueBestioles * f ) { fabrique = f; }

   std::vector<Bestiole> & getBestioles( void ) { return listeBestioles; };   // <-- À AJOUTER

   int getMortsAge( void ) const { return mortsAge; }
   int getMortsCollision( void ) const { return mortsCollision; }

   void step( void );

   // void addMember( const Bestiole & b ) { listeBestioles.push_back(b); listeBestioles.back().initCoords(width, height); }
   void addMember(Bestiole b)
   {
      b.initCoords(width, height);
      listeBestioles.push_back(std::move(b));
   }
   int nbVoisins( const Bestiole & b );


   bool tuerBestiole(int id);
   bool naissance();
   bool clonerBestiole(int id);
   bool changerPersonnalite(int id, TypeComportement type);
   
};


#endif
