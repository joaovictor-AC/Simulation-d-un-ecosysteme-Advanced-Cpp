// PersoMultiples.cpp
#include "PersoMultiples.h"
#include "Bestiole.h"
#include "Gregaire.h"
#include "Peureuse.h"
#include "Kamikaze.h"
#include "Prevoyante.h"
#include "Aleatoire.h"
#include <memory>

PersoMultiples::PersoMultiples()
   : courant( nullptr ), compteur( 0 ), vitesseNormale( 0. ), init( false )
{
}

PersoMultiples::PersoMultiples( const PersoMultiples & p )
   : courant( p.courant ? std::unique_ptr<Comportement>( p.courant->clone() ) : nullptr ),
     compteur( p.compteur ), vitesseNormale( p.vitesseNormale ), init( p.init )
{
}

void PersoMultiples::changer( Bestiole & b )
{
   b.setVitesse( vitesseNormale ); // annule une éventuelle fuite en cours

   switch ( Aleatoire::entier( 0, 3 ) ) { // jamais PersoMultiples : pas de récursion
      case 0 : courant = std::make_unique<Gregaire>();   break;
      case 1 : courant = std::make_unique<Peureuse>();   break;
      case 2 : courant = std::make_unique<Kamikaze>();   break;
      default: courant = std::make_unique<Prevoyante>(); break;
   }
   compteur = Aleatoire::entier( Bestiole::DUREE_PERSONNALITE_MIN,
                                 Bestiole::DUREE_PERSONNALITE_MAX );
}

void PersoMultiples::agir( Bestiole & b, const std::vector<Bestiole*> & proches, Bestiole * plusProche )
{
   if ( !init ) { vitesseNormale = b.getVitesse(); init = true; }

   if ( courant == nullptr || --compteur <= 0 )
      changer( b );

   courant->agir( b, proches, plusProche );
}